//gcc $(pkg-config --cflags --libs alsa) -lm ./alsa.cpp
#include <alsa/asoundlib.h>
#include <math.h>
#include <stdint.h>

const uint32_t sampleRate = 44100;
const uint32_t bufLen = sampleRate/10;

int main(int argc, const char** argv) {
    snd_pcm_t* pcm;
    int err = snd_pcm_open(&pcm, "default", SND_PCM_STREAM_PLAYBACK, 0);
    if(err < 0)
        printf("snd_pcm_open failed: %s\n", snd_strerror(err));
    assert(snd_pcm_set_params(pcm, SND_PCM_FORMAT_S16_LE, SND_PCM_ACCESS_RW_INTERLEAVED, 1, sampleRate, 1, 100000) >= 0);

    uint32_t phaseSampleCount = 0;

    int16_t buf[bufLen] = {};
    float freq = 440.0f;

    int fd = open("/dev/midi6", O_RDONLY);
    while(true) {
        pollfd pfd[1] = {
            {
                .fd = fd,
                .events = POLLIN,
                .revents = 0,
            }
        };
        while(poll(pfd, 1, 0) > 0) {
            uint8_t midi[3] = {};
            if(read(fd, midi, 3) == 3) {
                //printf("%02X n=%d vel %d\n", midi[0], midi[1], midi[2]);
                if(midi[1] == 0) {
                    freq = (midi[2] / 127.0f) * 440.0f;
                }
            }
        }
        for(uint32_t i = 0; i < bufLen; i++) {
            uint32_t cycleSamples = sampleRate / std::max(freq, 1.0f);
            phaseSampleCount += 1;
            phaseSampleCount %= cycleSamples;
            float phase = phaseSampleCount / (float)cycleSamples;

            static uint32_t waveType = 0;
            switch(waveType) {
            default:
            case 0: // sin
                buf[i] = (32676 / 1) * sin(2.0f * M_PI * phase);
                break;
            case 1: // sawtooth
                buf[i] = (32676 / 1) * phase;
                break;
            case 2: // reverse sawtooth
                buf[i] = (32676 / 1) * (1.0f - phase);
                break;
            case 3: // square
                buf[i] = phase > 0.5 ? 32676 : 0;
                break;
            }
        }
        snd_pcm_writei(pcm, buf, bufLen);
    }
    return 0;
}
