#include <squirrel.h>
#include <sqstdaux.h>
#include <sqstdmath.h>
#include <sqstdstring.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
static char out[1024*1024];static size_t used=0;
static void append(const char* fmt,...){if(used>=sizeof(out)-1)return;va_list v;va_start(v,fmt);int n=vsnprintf(out+used,sizeof(out)-used,fmt,v);va_end(v);if(n>0)used+=((size_t)n<sizeof(out)-used?(size_t)n:sizeof(out)-used-1);}
static void print_cb(HSQUIRRELVM,const SQChar*fmt,...){if(used>=sizeof(out)-1)return;va_list v;va_start(v,fmt);int n=vsnprintf(out+used,sizeof(out)-used,fmt,v);va_end(v);if(n>0)used+=((size_t)n<sizeof(out)-used?(size_t)n:sizeof(out)-used-1);}
static void error_cb(HSQUIRRELVM,const SQChar*desc,const SQChar*source,SQInteger line,SQInteger col){append("%s:%lld:%lld: %s\n",source,(long long)line,(long long)col,desc);}
extern "C" {
__attribute__((export_name("bb_output"))) const char* bb_output(){return out;}
__attribute__((export_name("bb_alloc"))) char* bb_alloc(int n){return (char*)malloc(n);}
__attribute__((export_name("bb_free"))) void bb_free(void*p){free(p);}
__attribute__((export_name("bb_check"))) int bb_check(const char*p,int n,const char*name,int execute){used=0;out[0]=0;HSQUIRRELVM vm=sq_open(1024);sq_setprintfunc(vm,print_cb,print_cb);sqstd_seterrorhandlers(vm);sq_pushroottable(vm);sqstd_register_mathlib(vm);sqstd_register_stringlib(vm);sq_pop(vm,1);sq_setcompilererrorhandler(vm,error_cb);int result=0;if(SQ_FAILED(sq_compilebuffer(vm,p,n,name,SQTrue)))result=1;else if(execute){sq_pushroottable(vm);if(SQ_FAILED(sq_call(vm,1,SQFalse,SQTrue)))result=2;}sq_close(vm);return result;}
}
