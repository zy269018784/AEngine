#include <GMultiMedia/GRemuxer.h>

int Remux(int argc, char **argv)
{
    GRemuxer *Remuxer = new GRemuxer();

    const char *in_filename, *out_filename;
    int ret;

    if (argc < 3) {
        printf("usage: %s input output\n"
               "API example program to remux a media file with libavformat and libavcodec.\n"
               "The output format is guessed according to the file extension.\n"
               "\n", argv[0]);
        return 1;
    }

    in_filename  = argv[1];
    out_filename = argv[2];
#if 0
    ret = Remuxer->Init(in_filename, out_filename);
    if (ret < 0)
    {
        fprintf(stderr, "Init Remuxer Failed");
    }

   Remuxer->InitStream();

   Remuxer->Remux();
#elif 1
    Remuxer->Begin(in_filename);

    Remuxer->Remux(out_filename);

    //Remuxer->Remux("out3.mp4");

    Remuxer->End();
#endif
    return 0;
}
