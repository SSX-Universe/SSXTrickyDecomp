#ifndef AI_ASYNCBIGFILE_H
#define AI_ASYNCBIGFILE_H

// 0x14 bytes including the trailing vtable pointer.
struct tBigFileRequest;
class cAsyncBigFile {
public:
    cAsyncBigFile();
    virtual ~cAsyncBigFile();
    virtual void func_0023BE90(const char* path, int flags);
    virtual void func_0023BEA0();
    virtual void func_0023BE98(const char* path, int flags);
    virtual void func_0023BEA8();
    virtual int func_0023D080() { return Unknown00; }
    // Descriptive name: Starts the loads that are waiting for this archive, when it's open and allowed to.
    virtual void startPendingLoads();
    // Descriptive name: Copies the path in the form the archive wants, with or without the leading bar.
    virtual void getArchivePath(char* dest, const char* path);
    // Descriptive name: Starts an asynchronous load of the path and sets the finish callback on it.
    virtual int startLoad(const char* path, int flags);
    // Descriptive name: Cancels and releases the request's asynchronous load.
    virtual void cancelLoad(tBigFileRequest* request);
    // Descriptive name: Drops a reference to the request and frees it when the last one is gone.
    virtual void releaseFile(int index);
    // Descriptive name: Tells whether the request has finished loading.
    virtual bool isLoaded(int index);
    // Descriptive name: Unpacks the loaded file into a buffer the request keeps, and returns it.
    virtual char* getFile(int index, int flags);
    // Descriptive name: Unpacks the loaded file into a new buffer that belongs to the caller, and returns it.
    virtual char* takeFile(int index, int flags, const char* name);
    // Descriptive name: Counts the requests that haven't finished loading.
    virtual int getNumPending();
    // Descriptive name: Returns the request for the file, adding a reference to an existing one or making a new one.
    virtual int requestFile(const char* path, int flags, int arg3, int arg4);
    // Descriptive name: Unpacks the loaded file into the caller's buffer and frees the packed data.
    void readFile(int index, void* dest);
    // Descriptive name: Returns the unpacked size of the loaded file.
    int getFileSize(int index);
    // Retail has the copies of these in the reverse order.
    int func_0023D078() { return Unknown08; }
    void func_0023D070() { Unknown08 = 0; }
    void func_0023D060() { Unknown08 = 1; }
    int func_0023D058() { return Unknown0C; }
    void func_0023D050() { Unknown0C = false; }
    void func_0023D040() { Unknown0C = true; }

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ bool Unknown0C;
};

class cMemoryBigFile : public cAsyncBigFile {
public:
    cMemoryBigFile();
    virtual ~cMemoryBigFile();
    virtual void func_0023BE90(const char* path, int flags);
    virtual void func_0023BEA0();
    // Descriptive name: Starts the loads that are waiting for this archive, when it's open and allowed to.
    virtual void startPendingLoads();
    // Descriptive name: Copies the path in the form the archive wants, with or without the leading bar.
    virtual void getArchivePath(char* dest, const char* path);
    // Descriptive name: Drops a reference to the request and frees it when the last one is gone.
    virtual void releaseFile(int index);
    // Descriptive name: Tells whether the request has finished loading.
    virtual bool isLoaded(int index);
    // Descriptive name: Unpacks the loaded file into a buffer the request keeps, and returns it.
    virtual char* getFile(int index, int flags);
    // Descriptive name: Unpacks the loaded file into a new buffer that belongs to the caller, and returns it.
    virtual char* takeFile(int index, int flags, const char* name);

    /* 0x14 */ void* Data;
};

#endif
