//gcc $(pkg-config --cflags --libs alsa) -lm ./alsa.cpp
#include <alsa/asoundlib.h>
#include <math.h>
#include <stdint.h>

int main(int argc, const char** argv) {
    snd_pcm_t* pcm;
    int err = snd_pcm_open(&pcm, "default", SND_PCM_STREAM_PLAYBACK, 0);
    if(err < 0)
        printf("snd_pcm_open failed: %s\n", snd_strerror(err));
    assert(snd_pcm_set_params(pcm, SND_PCM_FORMAT_S16_LE, SND_PCM_ACCESS_RW_INTERLEAVED, 1, 44100, 1, 100000) >= 0);
    int16_t buf[44100];
    for(uint32_t i = 0; i < 44100; i++) {
        buf[i] = (32676 / 1) * sin(2.0f * M_PI * 440.0f * i / 44100.0f);
    }

    while(true) {
        snd_pcm_writei(pcm, buf, 44100);
    }
    return 0;
}
