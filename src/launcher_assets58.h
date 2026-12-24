#ifndef UMK3_LAUNCHER_ASSETS58_H
#define UMK3_LAUNCHER_ASSETS58_H
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <bcrypt.h>
#include <wchar.h>
#include <stdio.h>
#include <string.h>
#define PATH58_CAP 4096
enum { ROM58_OK, ROM58_MISSING, ROM58_IO, ROM58_MISMATCH };
static int file58(const wchar_t *path) {
    DWORD a=GetFileAttributesW(path);
    return a!=INVALID_FILE_ATTRIBUTES && !(a&FILE_ATTRIBUTE_DIRECTORY);
}
static int join58(const wchar_t *base,const wchar_t *relative,wchar_t *out) {
    wchar_t raw[PATH58_CAP];
    int n=swprintf(raw,PATH58_CAP,L"%ls\\%ls",base,relative);
    if(n<0 || n>=PATH58_CAP)return 0;
    DWORD count=GetFullPathNameW(raw,PATH58_CAP,out,NULL);
    return count>0 && count<PATH58_CAP;
}
/* Read only: exact original asset identity, not a security signature. */
static int rom58_check(const wchar_t *path) {
    static const unsigned char expected[20]={0xbf,0x2d,0xa4,0xa7,0xae,0x7a,0xa4,0x28,0xb0,0xb3,0x16,0x58,0x1f,0x65,0xb2,0x80,0xdc,0x3b,0xa3,0x56};
    if(!file58(path))return ROM58_MISSING;
    HANDLE file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_FLAG_SEQUENTIAL_SCAN,NULL);
    if(file==INVALID_HANDLE_VALUE)return ROM58_IO;
    BCRYPT_ALG_HANDLE algorithm=NULL;BCRYPT_HASH_HANDLE hash=NULL;
    LARGE_INTEGER size;int result=ROM58_IO;
    if(!GetFileSizeEx(file,&size))goto done;
    if(size.QuadPart!=0x400000){result=ROM58_MISMATCH;goto done;}
    if(BCryptOpenAlgorithmProvider(&algorithm,BCRYPT_SHA1_ALGORITHM,NULL,0)<0)goto done;
    if(BCryptCreateHash(algorithm,&hash,NULL,0,NULL,0,0)<0)goto done;
    unsigned char buffer[65536],digest[20];DWORD got;unsigned long long total=0;
    for(;;){
        if(!ReadFile(file,buffer,sizeof buffer,&got,NULL))goto done;
        if(!got)break;
        total+=got;
        if(BCryptHashData(hash,buffer,got,0)<0)goto done;
    }
    if(BCryptFinishHash(hash,digest,sizeof digest,0)<0)goto done;
    result=total==0x400000 && !memcmp(digest,expected,sizeof expected)?ROM58_OK:ROM58_MISMATCH;
done:
    if(hash)BCryptDestroyHash(hash);
    if(algorithm)BCryptCloseAlgorithmProvider(algorithm,0);
    CloseHandle(file);return result;
}
static int remember58(const wchar_t *config,const wchar_t *path) {
    HANDLE file=CreateFileW(config,GENERIC_WRITE,FILE_SHARE_READ,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(file!=INVALID_HANDLE_VALUE){
        const unsigned char bom[]={0xff,0xfe};DWORD written=0;
        int ok=WriteFile(file,bom,sizeof bom,&written,NULL) && written==sizeof bom;
        CloseHandle(file);if(!ok)return 0;
    }else if(GetLastError()!=ERROR_FILE_EXISTS && GetLastError()!=ERROR_ALREADY_EXISTS)return 0;
    return WritePrivateProfileStringW(L"Assets",L"ROM",path,config)!=0;
}
static int discover58(const wchar_t *folder,const wchar_t *config,wchar_t *rom) {
    rom[0]=0;
    GetPrivateProfileStringW(L"Assets",L"ROM",L"",rom,PATH58_CAP,config);
    if(*rom && rom58_check(rom)==ROM58_OK)return 1;
    wchar_t parent[PATH58_CAP];wcsncpy(parent,folder,PATH58_CAP);parent[PATH58_CAP-1]=0;
    for(unsigned depth=0;depth<16;depth++){
        if(join58(parent,L"input\\ultimate mortal kombat 3 (usa).bin",rom) && rom58_check(rom)==ROM58_OK)return 1;
        if(join58(parent,L"07_BASE_Y_REFERENCIAS\\ROM_base\\ultimate mortal kombat 3 (usa).bin",rom) && rom58_check(rom)==ROM58_OK)return 1;
        wchar_t *slash=wcsrchr(parent,L'\\');if(!slash || slash<=parent+2)break;*slash=0;
    }
    rom[0]=0;return 0;
}
#endif
