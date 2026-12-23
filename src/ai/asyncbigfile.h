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
    virtual int func_0023D080();
    virtual void func_0023C088();
    virtual void func_0023C190(char* dest, const char* path);
    virtual int func_0023C010(const char* path, int flags);
    virtual void func_0023C050(tBigFileRequest* request);
    virtual void func_0023C8D0(int index);
    virtual bool func_0023C370(int index);
    virtual char* func_0023C398(int index, int flags);
    virtual char* func_0023C5C0(int index, int flags, const char* name);
    virtual int func_0023C1D0();
    virtual int func_0023C210(const char* path, int flags, int arg3, int arg4);
    void func_0023C818(int index, void* dest);
    int func_0023C7C8(int index);
    void func_0023D040();
    void func_0023D050();
    int func_0023D058();
    void func_0023D060();
    void func_0023D070();
    int func_0023D078();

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
    virtual void func_0023C088();
    virtual void func_0023C190(char* dest, const char* path);
    virtual void func_0023C8D0(int index);
    virtual bool func_0023C370(int index);
    virtual char* func_0023C398(int index, int flags);
    virtual char* func_0023C5C0(int index, int flags, const char* name);

    /* 0x14 */ void* Data;
};

#endif
