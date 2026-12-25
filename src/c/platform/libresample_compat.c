#include <libresample.h>
#include <stdlib.h>
#include <string.h>

/* need review */

typedef struct WebResample {
    int channels;
    double min_factor;
    double max_factor;
} WebResample;

int resample_init(int low_quality, int high_quality)
{
    (void)low_quality;
    (void)high_quality;
    return 1;
}

void resample_deinit(void)
{
}

void *resample_open(int quality, int channels, double min_factor, double max_factor)
{
    WebResample *rs = calloc(1, sizeof(WebResample));
    (void)quality;
    if (rs == NULL) {
        return NULL;
    }
    rs->channels = channels;
    rs->min_factor = min_factor;
    rs->max_factor = max_factor;
    return rs;
}

int resample_process(void *handle, double factor, float *in, int in_len, int last,
                     int *in_used, float *out, int out_len)
{
    WebResample *rs = (WebResample *)handle;
    int channels;
    int produced = 0;
    int consumed = 0;
    int i;

    (void)last;
    if (in_used != NULL) {
        *in_used = 0;
    }
    if (rs == NULL || in == NULL || out == NULL || out_len <= 0 || in_len <= 0) {
        return 0;
    }
    channels = rs->channels > 0 ? rs->channels : 1;
    for (i = 0; i < in_len; i++) {
        int prev = (int)(i * factor);
        int target = (int)((i + 1) * factor);
        int need = target - prev;
        if (need < 0) {
            need = 0;
        }
        if (produced + need > out_len) {
            need = out_len - produced;
            if (need < 0) {
                need = 0;
            }
        }
        while (need-- > 0) {
            int c;
            for (c = 0; c < channels; c++) {
                out[produced * channels + c] = in[i * channels + c];
            }
            produced++;
        }
        consumed = i + 1;
        if (produced >= out_len) {
            break;
        }
    }
    if (in_used != NULL) {
        *in_used = consumed;
    }
    return produced;
}

void resample_reset(void *handle)
{
    (void)handle;
}

void resample_close(void *handle)
{
    free(handle);
}
