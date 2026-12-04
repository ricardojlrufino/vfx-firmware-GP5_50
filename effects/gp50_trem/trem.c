/* VFX Trem for the Valeton GP-50 DSP (Cortex-M4F), MOD block, module ABI of map 5.3. Hand-written to that ABI,
 * not built through the spec's adapter (no target gp50 exists yet). No libc, no libm, no division.
 * params are raw knob values, as the factory modules read them: [0] Depth 0..100, [1] Rate in Hz (0.1..10).
 * Input is mono in L (as the factory modules); the result goes to L and R. When the block is off the buffer is left
 * alone (no tail). State lives right after the code, in the window's zeroed spare room (.bss at the end of .text). */
#include <stdint.h>

struct state { float depth; float phase; };
static struct state st;          /* linked after .text, inside the 0x2000-byte MOD window */

#define SR_INV (1.0f / 44100.0f)  /* 44.1 kHz from the firmware's constants; not measured on the pedal */

int init(const float *params, const uint32_t *beat_ms)
{
    (void)beat_ms;
    st.depth = params[0] * 0.01f;
    st.phase = 0.0f;
    return 0;
}

static inline float sine_approx(float u)   /* u in [0,1): ~sin(2*pi*u), parabola, peak error ~ 0.056 */
{
    float x = u * 2.0f;
    if (x > 1.0f) x -= 2.0f;
    float ax = x < 0.0f ? -x : x;
    return 4.0f * x * (1.0f - ax);
}

void process(float *buf, uint16_t frames, const float *params, uint32_t r3, const uint8_t *on,
             const uint32_t *beat_ms, uint32_t r7)
{
    (void)r3; (void)beat_ms; (void)r7;
    if (!*on || frames == 0) return;
    float r = params[1];
    r = r < 0.1f ? 0.1f : (r > 20.0f ? 20.0f : r);
    float inc = r * SR_INV;
    float target = params[0] * 0.01f;
    target = target < 0.0f ? 0.0f : (target > 1.0f ? 1.0f : target);
    float d = st.depth, dstep = (target - d) * (1.0f / 64.0f);   /* frames is 64 in this firmware */
    float ph = st.phase;
    for (uint16_t i = 0; i < frames; i++) {
        d += dstep;
        float g = 1.0f - d * 0.5f * (1.0f + sine_approx(ph));
        float v = buf[2 * i] * g;
        buf[2 * i] = v;
        buf[2 * i + 1] = v;
        ph += inc;
        if (ph >= 1.0f) ph -= 1.0f;
    }
    st.depth = d;
    st.phase = ph;
}
