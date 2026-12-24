// Sony's Deci2 calls and the kernel's interrupt switches, for gamesock/deci2copydatacommdriver.
#ifndef DECI2_CALLEES_H
#define DECI2_CALLEES_H

#ifdef __cplusplus
extern "C" {
#endif

// The events that a handler is called for (Sony's names)
#define SCE_DECI2_READ 1
#define SCE_DECI2_READDONE 2
#define SCE_DECI2_WRITE 3
#define SCE_DECI2_WRITEDONE 4
#define SCE_DECI2_CHSTATUS 5
#define SCE_DECI2_ERROR 6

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
