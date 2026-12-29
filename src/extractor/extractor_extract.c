#include <cbutil/extractor/extractor.h>

#include <string.h>

#include <unistd.h>

CBExtractorError CBExtractor_extract(CBExtractor *extractor, char *path) {
    if (!extractor || !path) {
        return CB_EXTRACTOR_ERROR_NULLPTR;
    }
    if (extractor->fd < 0) {
        return CB_EXTRACTOR_ERROR_IO;
    }
    lseek(extractor->fd, 0, SEEK_SET);
    uint8_t buf[512];
    ssize_t bytes_read = read(extractor->fd, buf, 512);
    if (bytes_read != 512) {
        return CB_EXTRACTOR_ERROR_INVALID_IMAGE;
    }
    if (memcmp(buf, "CYANBOOK", 8)) {
        return CB_EXTRACTOR_ERROR_INVALID_IMAGE;
    }
    uint64_t album_count = *(uint64_t*)(buf + 8);
    uint64_t track_count = *(uint64_t*)(buf + 16);
    long track_start = (album_count + 1) << 9;
    if (extractor->verbose) {
        fprintf(
            stderr,
            "Extracting image conataining %lu albums and %lu tracks\n",
            album_count,
            track_count
        );
    }
    uint64_t track_ctr = 0;
    for (uint64_t i = 0; i < album_count; ++i) {
        bytes_read = read(extractor->fd, buf, 512);
        if (bytes_read != 512) {
            return CB_EXTRACTOR_ERROR_INVALID_IMAGE;
        }
        if (buf[511]) {
            return CB_EXTRACTOR_ERROR_INVALID_IMAGE;
        }
        if (
            extractor->album_start != -1llu &&
            i < extractor->album_start) {
            continue;
        }
        if (
            extractor->album_end != -1llu &&
            i > extractor->album_end) {
            continue;
        }
        uint64_t track_count = *(uint64_t*)buf;
        uint64_t track_offset = *(uint64_t*)(buf + 8);
        if (extractor->verbose) {
            fprintf(
                stderr,
                "Extracting Album %lu:\n"
                "  Track Count: %lu\n"
                "  Track Offset: %lu\n"
                "  Name: %s\n",
                i + 1,
                track_count,
                track_offset,
                (char*)buf + 16
            );
        }
        if (extractor->verbose) {
            fprintf(stderr, "  Extracting Tracks:\n");
        }
        long cur_pos = lseek(extractor->fd, 0, SEEK_CUR);
        lseek(extractor->fd, track_start + (track_offset << 9), SEEK_SET);
        for (uint64_t j = 0; j < track_count; ++j, ++track_ctr) {
            bytes_read = read(extractor->fd, buf, 512);
            if (bytes_read != 512) {
                return CB_EXTRACTOR_ERROR_INVALID_IMAGE;
            }
            if (extractor->verbose) {
                fprintf(
                    stderr,
                    "    Extracting Track %lu (%lu)\n"
                    "      Data Offset: %lu\n"
                    "      Data Size: %lu\n"
                    "      fmt Chunk: ",
                    track_ctr + 1,
                    j + 1,
                    *(uint64_t*)buf,
                    *(uint64_t*)(buf + 8)
                );
            }
            uint8_t *iter = buf + 16;
            for (uint64_t k = 0; k < 16; ++k, ++iter) {
                fprintf(stderr, "%02hhX ", *iter);
            }
            fputc(10, stderr);
            fprintf(
                stderr,
                "      Reverse Album Lookup: %lu (Album %lu)\n"
                "      Name: %s\n",
                *(uint64_t*)iter,
                *(uint64_t*)iter + 1,
                (char*)(iter + 8)
            );
        }
        lseek(extractor->fd, cur_pos, SEEK_SET);
    }
    return CB_EXTRACTOR_ERROR_NONE;
}
