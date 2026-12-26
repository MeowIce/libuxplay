// Exercise the engine callbacks without opening network sockets or a render window.
#include "../uxplay.cpp"

static void expect_requests(bool active) {
    for (auto type : {PowerRequestSystemRequired, PowerRequestDisplayRequired}) {
        // Probe only our own request. A second decrement must fail: no leaked references.
        bool held = PowerClearRequest(windows_power_request, type) != FALSE;
        if (held != active || PowerClearRequest(windows_power_request, type)) {
            fprintf(stderr, "Unexpected request count for type %d (expected %d)\n", type, active);
            exit(1);
        }
        if (held && !PowerSetRequest(windows_power_request, type)) exit(1);
    }
}

int main() {
    if (!windows_screensaver_request_init()) return 1;
    expect_requests(false);
    for (const char *sink : {"d3d11videosink", "d3d12videosink", "autovideosink"}) {
        videosink = sink;
        mirror_video_running(nullptr, true);
        mirror_video_running(nullptr, true);
        expect_requests(true);
        mirror_video_running(nullptr, false);
        expect_requests(false);
    }
    mirror_video_running(nullptr, true);
    audio_running(nullptr, true);
    mirror_video_running(nullptr, false);
    expect_requests(true);
    audio_running(nullptr, false);
    expect_requests(false);

    use_video = false;
    mirror_video_running(nullptr, true);
    expect_requests(false);
    audio_running(nullptr, true);
    expect_requests(true);
    audio_running(nullptr, false);
    expect_requests(false);
    use_video = true;
    audio_running(nullptr, true);
    mirror_video_running(nullptr, true);
    audio_running(nullptr, false);
    expect_requests(true);
    mirror_video_running(nullptr, false);
    expect_requests(false);
    windows_screensaver_request_destroy();

    char name[] = "uxplay", option[] = "-scrsv", value[] = "0";
    char *args[] = { name, option, value, nullptr };
    parse_arguments(3, args);
    if (!windows_screensaver_request_init()) return 1;
    mirror_video_running(nullptr, true);
    audio_running(nullptr, true);
    if (windows_power_request != INVALID_HANDLE_VALUE) return 1;
    windows_screensaver_request_destroy();

    value[0] = '2';
    parse_arguments(3, args);
    if (!windows_screensaver_request_init()) return 1;
    expect_requests(true);
    mirror_video_running(nullptr, false);
    audio_running(nullptr, false);
    expect_requests(true);
    windows_screensaver_request_destroy();

    value[0] = '1';
    parse_arguments(3, args);
    if (!windows_screensaver_request_init()) return 1;
    expect_requests(false);
    windows_stream_running(HLS, true);
    audio_running(nullptr, true);
    windows_stream_running(HLS, false);
    expect_requests(true);
    audio_running(nullptr, false);
    expect_requests(false);
    windows_screensaver_request_destroy();
    return 0;
}
