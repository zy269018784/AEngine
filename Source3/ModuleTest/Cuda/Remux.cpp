#include <GMultiMedia/GRemuxer.h>

int Remux(int argc, char **argv)
{
    if (argc < 3) {
        printf("usage: %s input output\n"
               "API example program to remux a media file with libavformat and libavcodec.\n"
               "The output format is guessed according to the file extension.\n"
               "\n", argv[0]);
        return 1;
    }

    const char *in_filename, *out_filename;
    int ret;
    in_filename  = argv[1];
    out_filename = argv[2];

    GRemuxer *Remuxer = new GRemuxer();
#if 1
    Remuxer->Begin(in_filename);

    Remuxer->Remux(out_filename, AV_CODEC_ID_HEVC,  AV_CODEC_ID_MP3);

   // Remuxer->Remux(out_filename, AV_CODEC_ID_H264,  AV_CODEC_ID_MP3);

   // Remuxer->Remux("out3.mp4");

    Remuxer->End();
#endif
    return 0;
}
