// Sony's Deci2 calls and the kernel's interrupt switches, for gamesock/deci2copydatacommdriver.
#ifndef DECI2_CALLEES_H
#define DECI2_CALLEES_H

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*tDeci2Handler)(int event, int parameter, void* context);

int ps2sdk__sceDeci2Open(unsigned short protocol, void* context, tDeci2Handler handler);
int sceDeci2ReqSend(int socket, char destination);
int sceDeci2ExSend(int socket, void* data, unsigned short size);
int sceDeci2ExRecv(int socket, void* data, unsigned short size);
int DIntr(void);
int EIntr(void);

void CDeci2CopyDataDriver__DeciHandler(int event, int parameter, void* context);

#ifdef __cplusplus
}
#endif

#endif /* DECI2_CALLEES_H */
