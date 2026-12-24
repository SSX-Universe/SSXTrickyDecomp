#ifndef AI_ASYNCBIGFILE_H
#define AI_ASYNCBIGFILE_H

#include "realmemlib.h"

struct tBigFileRequest;

// Loads files from an archive (.big) in the background. Its functions' names are descriptive, but for func_0023BEA8. Size 0x14.
class cAsyncBigFile {
public:
    cAsyncBigFile();
    virtual ~cAsyncBigFile();
    // These four do nothing here; cMemoryBigFile loads the whole archive in open and frees it in close.
    virtual void open(const char* path, int flags);
    virtual void close();
    virtual void openAsync(const char* path, int flags);
    virtual void func_0023BEA8();
    virtual int isOpen() { return IsOpen; }
    // Starts the loads that are waiting for this archive, when it's open and allowed to.
    virtual void startPendingLoads();
    // Copies the path in the form the archive wants, with or without the leading bar.
    virtual void getArchivePath(char* dest, const char* path);
    // Starts an asynchronous load of the path and sets the finish callback on it.
    virtual int startLoad(const char* path, int flags);
    // Cancels and releases the request's asynchronous load.
    virtual void cancelLoad(tBigFileRequest* request);
    // Drops a reference to the request and frees it when the last one is gone.
    virtual void releaseFile(int index);
    // Tells whether the request has finished loading.
    virtual bool isLoaded(int index);
    // Unpacks the loaded file into a buffer the request keeps, and returns it.
    virtual char* getFile(int index, int flags);
    // Unpacks the loaded file into a new buffer that belongs to the caller, and returns it.
    virtual char* takeFile(int index, int flags, const char* name);
    // Counts the requests that haven't finished loading.
    virtual int getNumPending();
    // Returns the request for the file, adding a reference to an existing one or making a new one.
    virtual int requestFile(const char* path, int flags, int arg3, int arg4);
    // Unpacks the loaded file into the caller's buffer and frees the packed data.
    void readFile(int index, void* dest);
    // Returns the unpacked size of the loaded file.
    int getFileSize(int index);
    int getIsLoading() { return IsLoading; }
    void clearIsLoading() { IsLoading = 0; }
    void setIsLoading() { IsLoading = 1; }
    int isOneAtATime() { return OneAtATime; }
    void clearOneAtATime() { OneAtATime = false; }
    void setOneAtATime() { OneAtATime = true; }

    /* 0x00 */ int IsOpen;
    /* 0x04 */ int ArchiveHandle;
    /* 0x08 */ int IsLoading;   // whether a load is under way; only kept if OneAtATime is set
    /* 0x0C */ bool OneAtATime; // whether a load only starts once the one before it has finished
};

class cMemoryBigFile : public cAsyncBigFile {
public:
    cMemoryBigFile();
    virtual ~cMemoryBigFile();
    virtual void open(const char* path, int flags);
    virtual void close();
    // Starts the loads that are waiting for this archive, when it's open and allowed to.
    virtual void startPendingLoads();
    // Copies the path in the form the archive wants, with or without the leading bar.
    virtual void getArchivePath(char* dest, const char* path);
    // Drops a reference to the request and frees it when the last one is gone.
    virtual void releaseFile(int index);
    // Tells whether the request has finished loading.
    virtual bool isLoaded(int index);
    // Unpacks the loaded file into a buffer the request keeps, and returns it.
    virtual char* getFile(int index, int flags);
    // Unpacks the loaded file into a new buffer that belongs to the caller, and returns it.
    virtual char* takeFile(int index, int flags, const char* name);

    /* 0x14 */ void* Data;
};

#endif
