#include <dlfcn.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
int main(int argc,char** argv){
    assert(argc==2);
    void* lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
    if(!lib){fprintf(stderr,"dlopen: %s\n",dlerror());return 1;}
    uint32_t (*version)(void)=(uint32_t(*)(void))dlsym(lib,"ciphergg_abi_version");
    assert(version&&version()==1);
    assert(dlsym(lib,"ciphergg_create"));
    assert(dlsym(lib,"ciphergg_run_frame"));
    assert(dlsym(lib,"ciphergg_destroy"));
    dlclose(lib);puts("dlopen API symbols: PASS");return 0;
}
