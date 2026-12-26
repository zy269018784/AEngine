#include <iostream>
#include <GMultiMedia/GRemuxer.h>
int Remux(int argc, char **argv)
{
    const char *src_filename = argv[1];
    int stream_index = 0;

    GRemuxer *Remuxer = new GRemuxer();
    printf("debug 1\n");
    Remuxer->OpenInput(src_filename, NULL, NULL);
    printf("debug 2\n");
    Remuxer->FormatFindStreamInfo(NULL);
    printf("debug 3\n");
    stream_index = Remuxer->FindVideoStream();
    printf("video stream index is %d\n", stream_index);

    stream_index = Remuxer->FindAudioStream();
    printf("audio stream index is %d\n", stream_index);
    std::cout << "Remuxer" <<std::endl;

    delete Remuxer;
    return 0;
}