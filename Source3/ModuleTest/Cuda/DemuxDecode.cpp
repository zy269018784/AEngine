#include <GMultiMedia/GRemuxer.h>
#include <GMultiMedia/GDemuxer.h>
#include <GMultiMedia/GDecoder.h>
#include <GMultiMedia/GPacket.h>
using namespace GMultiMedia;
int DemuxDecode(int argc, char **argv)
{
    GDeMuxer *Demuxer = new GDeMuxer();

    Demuxer->OpenInput("1.mp4", nullptr, nullptr);

    Demuxer->FormatFindStreamInfo(nullptr);

    Demuxer->AddVideoDecoder();
    Demuxer->AddAudioDecoder();

    Demuxer->DumpFormat(0, "1.mp4", 0);

    GPacket *packet = new GPacket();

    int ret = 0;
    ret = Demuxer->ReadFrame(packet);
    if (AVERROR_EOF == ret) {
        printf("end of file\n");
        return -1;
    } else if (ret < 0) {
        fprintf(stderr, "Error Read Frame: %d\n", ret);
        return -1;
    }

    auto Decoder = Demuxer->GetDecoder(0);

    DecodedDataHandle DecodedDataCallback = [](GFrame* Frame) -> int {
        printf("DecodedDataCallback: Frame = %p\n", Frame);
        if (!Frame)
            return -1;

        printf("DecodedDataCallback\n");

        return 0;
    };
    Decoder->DecodePacket(packet, DecodedDataCallback);

    return 0;
}