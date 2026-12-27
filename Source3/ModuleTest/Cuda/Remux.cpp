#include <iostream>
#include <GMultiMedia/GRemuxer.h>
int Remux(int argc, char **argv)
{
    const char *src_filename = "1.mp4";
    const char *dst_filename = "out.mp4";
    int stream_index = 0;

    GRemuxer *Remuxer = new GRemuxer();

    Remuxer->Init(src_filename, dst_filename);

    delete Remuxer;
    return 0;
}