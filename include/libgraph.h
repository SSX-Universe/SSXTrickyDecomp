#ifndef LIBGRAPH_H
#define LIBGRAPH_H

// Sony's GS library (libgraph.h). Only what decompiled code uses is declared.
#ifdef __cplusplus
extern "C" {
#endif

void sceGsResetPath(void);
int sceGsSyncPath(int mode, unsigned short timeout);
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);

#ifdef __cplusplus
}
#endif

#endif /* LIBGRAPH_H */
