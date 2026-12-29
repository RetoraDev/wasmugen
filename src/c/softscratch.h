#ifndef MUGEN_SOFTSCRATCH_H
#define MUGEN_SOFTSCRATCH_H

/* Reusable destination-line buffer for the upscaling drawers (one per translation unit). */
static unsigned int *Soft_ScratchLine(int cols)
{
    static unsigned int *buf;
    static int cap;

    if (cols > cap) {
        unsigned int *nb = realloc(buf, (size_t)cols * sizeof(unsigned int));

        if (nb == NULL) {
            return NULL;
        }
        buf = nb;
        cap = cols;
    }
    return buf;
}

#endif /* MUGEN_SOFTSCRATCH_H */
