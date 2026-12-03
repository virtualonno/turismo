#include "input_stream.h"
/* Close a recorded input stream, writing its pending run. */

void input_stream_finish(struct InputStream *stream)
{
    unsigned short ended;
    int repeat;

    if (stream != 0) {
        ended = stream->ended;
        stream->ended = 1;
        repeat = stream->repeat;
        if (ended == 0 && repeat >= 0) {
            input_stream_put_run(stream);
        }
    }
}

/* End-of-stream query for replay playback. */

int input_stream_ended(const struct InputStream *stream)
{
    return stream != 0 ? stream->ended : 1;
}
