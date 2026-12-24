/* Raw C stacks contain host addresses. This container is deliberately valid
 * only in the process that wrote it; validate identity and CRC before loading.
 * Portable, restartable states need a separate continuation representation. */
#include "rb_state.h"
typedef struct Umk3SessionHeader {
    char magic[8];
    uint64_t session;
    uint32_t bytes, crc;
} Umk3SessionHeader;
static uint64_t umk3_session_id(void)
{
    static uint64_t id;
    if (!id) {
        id = SDL_GetPerformanceCounter() ^ ((uint64_t)GetCurrentProcessId()<<32)
            ^ (uintptr_t)&id;
        if (!id) id=1;
    }
    return id;
}
static int umk3_session_save(const char *path)
{
    size_t cap=genesis_rb_bound();
    if (!cap || cap>32*1024*1024) return 0;
    uint8_t *body=malloc(cap);
    if (!body) return 0;
    size_t n=genesis_rb_save(body,cap);
    Umk3SessionHeader h={0};
    memcpy(h.magic,"UMK3S10",8); h.session=umk3_session_id();
    h.bytes=(uint32_t)n; h.crc=rom_crc32(body,n);
    char tmp[640];
    int len=snprintf(tmp,sizeof tmp,"%s.tmp.%llu",path,
        (unsigned long long)SDL_GetPerformanceCounter());
    int ok=n && len>0 && (size_t)len<sizeof tmp;
    FILE *f=ok?fopen(tmp,"wb"):NULL;
    ok=ok && f;
    if (f) {
        ok=fwrite(&h,sizeof h,1,f)==1 && fwrite(body,1,n,f)==n && !fflush(f);
        if (fclose(f)) ok=0;
    }
    free(body);
    if (ok) ok=MoveFileExA(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
    if (!ok && f) remove(tmp); /* Only this operation's unique temporary file. */
    fprintf(stderr,"[SAVE] session %s %s\n",ok?"saved":"failed (previous file retained)",path);
    return ok;
}
static int umk3_session_load(const char *path)
{
    FILE *f=fopen(path,"rb");
    Umk3SessionHeader h={0};
    uint8_t *body=NULL,*backup=NULL;
    int ok=0;
    if (!f) goto done;
    if (fread(&h,sizeof h,1,f)!=1 || memcmp(h.magic,"UMK3S10",8) ||
        h.session!=umk3_session_id() || !h.bytes || h.bytes>32*1024*1024) goto done;
    body=malloc(h.bytes);
    if (!body || fread(body,1,h.bytes,f)!=h.bytes || fgetc(f)!=EOF || ferror(f) ||
        rom_crc32(body,h.bytes)!=h.crc) goto done;
    size_t cap=genesis_rb_bound();
    backup=malloc(cap);
    size_t n=backup?genesis_rb_save(backup,cap):0;
    if (!n) goto done;
    ok=genesis_rb_load(body,h.bytes);
    if (!ok) {
        if (!genesis_rb_load(backup,n)) abort(); /* Never continue a partial restore. */
    } else {
        genesis_local_states_clear();
        audio_discard_playback();
    }
done:
    if (f) fclose(f);
    free(body); free(backup);
    fprintf(stderr,"[LOAD] session %s %s%s\n",ok?"loaded":"rejected",path,
        ok?"":" (requires an intact state from this running session; v09/other sessions unsupported)");
    return ok;
}
