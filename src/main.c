#include <cbutil/builder/builder.h>
#include <cbutil/extractor/extractor.h>

#include <stdio.h>

#include <unistd.h>
#include <fcntl.h>

int main(void) {
    CBBuilder builder;
    CBBuilderError error = CBBuilder_initialize(&builder, true, 48000, 24);
    if (error) {
        fprintf(
            stderr,
            "Error initializing builder (%d): %s\n",
            error,
            CBBuilderErrorLookup[error]
        );
        return 1;
    }
    error = CBBuilder_build(&builder, "/mnt/vault/Audio/wave/");
    if (error) {
        fprintf(
            stderr,
            "Error building (%d): %s\n",
            error,
            CBBuilderErrorLookup[error]
        );
        return 1;
    }
    CBBuilder_log(&builder, stderr);
    int fd = open("dump.img", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        fprintf(
            stderr,
            "Error opening output file: %s\n",
            "dump.img"
        );
        return 1;
    }
    error = CBBuilder_write(&builder, fd);
    if (error) {
        close(fd);
        fprintf(
            stderr,
            "Error writing builder (%d): %s\n",
            error,
            CBBuilderErrorLookup[error]
        );
        return 1;
    }
    close(fd);
    error = CBBuilder_finalize(&builder);
    if (error) {
        fprintf(
            stderr,
            "Error finalizing builder (%d): %s\n",
            error,
            CBBuilderErrorLookup[error]
        );
        return 1;
    }
    fd = open("dump.img", O_RDONLY);
    CBExtractor extractor;
    CBExtractorError err_extractor =
        CBExtractor_initialize(&extractor, true, fd);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error initializing extractor (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
        return 1;
    }
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_ALL, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_ALBUM, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    extractor.album_start = 1;
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_ALL, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_ALBUM, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    extractor.album_end = 1;
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_ALL, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_ALBUM, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    extractor.album_start = -1;
    extractor.album_end = 1;
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_ALL, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_ALBUM, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_TRACK, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    extractor.track_start = 6;
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_TRACK, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    extractor.track_end = 9;
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_TRACK, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    extractor.track_start = -1;
    err_extractor =
        CBExtractor_list(&extractor, CB_EXTRACTOR_LIST_MODE_TRACK, stdout);
    if (err_extractor) {
        fprintf(
            stderr,
            "Error listing image (%d): %s\n",
            err_extractor,
            CBExtractorErrorLookup[err_extractor]
        );
        close(fd);
    }
    close(fd);
    return 0;
}
