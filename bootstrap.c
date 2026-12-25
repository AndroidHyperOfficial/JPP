// SodiumPlus 1.0 Bootstrap Compiler (generated from sodiumplus.sdp + modules)
// Build: clang -O3 -Wno-everything bootstrap.c -pthread -lm -o sodiumplus
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>
#include <ctype.h>
#include <unistd.h>
#include <time.h>
#include <regex.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <dirent.h>
typedef struct String String;
struct String {
    char* data;
    int64_t len;
};
String String_from(char* raw){
int64_t len=raw ?(int64_t )strlen (raw ):0 ;
char* buf=(char *)malloc ((size_t )len +1 );
if(raw )memcpy (buf ,raw ,(size_t )len );
buf [len ]='\0' ;
String s ={
buf ,len }
;
return s ;
}
String String_concat(String *self, String other){
__auto_type total=self->len+other .len ;
char* buf=(char *)malloc ((size_t )total +1 );
if(self->data)memcpy (buf ,self->data,(size_t )self->len);
if(other .data )memcpy (buf +self->len,other .data ,(size_t )other .len );
buf [total ]='\0' ;
String s ={
buf ,total }
;
return s ;
}
String sdp_fmt(char* fmt, ...){
char buf [4096 ];
va_list args ;
va_start (args ,fmt );
vsnprintf (buf ,sizeof (buf ),fmt ,args );
va_end (args );
return String_from (buf );
}
void sdp_print_cstr(char* s){
printf ("%s\n",s ?s :"null");
}
void sdp_print_jstr(String s){
printf ("%s\n",s .data ?s .data :"");
}
void sdp_print_int(int64_t v){
printf ("%lld\n",(long long )v );
}
void sdp_print_float(double v){
printf ("%g\n",v );
}
void sdp_print_bool(bool v){
printf ("%s\n",v ?"true":"false");
}
#define println(x) _Generic((x), \
    char*: sdp_print_cstr, \
    const char*: sdp_print_cstr, \
    String: sdp_print_jstr, \
    double: sdp_print_float, \
    float: sdp_print_float, \
    bool: sdp_print_bool, \
    default: sdp_print_int)(x)
typedef int64_t (*JppMapFn )(int64_t );
typedef bool (*JppFilterFn )(int64_t );
typedef struct IntList IntList;
struct IntList {
    int64_t* items;
    int64_t len;
    int64_t cap;
};
IntList IntList_new(void){
IntList l ={
(int64_t *)calloc (16 ,sizeof (int64_t )),0 ,16 }
;
return l ;
}
void IntList_push(IntList *self, int64_t val){
if(self->len>=self->cap){
self->cap=self->cap?self->cap*2 :16 ;
self->items=(int64_t *)realloc (self->items,(size_t )self->cap*sizeof (int64_t ));
}
self->items[self->len++]=val ;
}
int64_t IntList_get(IntList *self, int64_t idx){
if(idx <0 ||idx >=self->len){
fprintf (stderr ,"panic: index %lld out of bounds (len %lld)\n",(long long )idx ,(long long )self->len);
exit (1 );
}
return self->items[idx ];
}
IntList IntList_map(IntList *self, JppMapFn f){
__auto_type out=IntList_new ();
for(int64_t i =0 ;
i <self->len;
i ++)IntList_push (&out ,f (self->items[i ]));
return out ;
}
IntList IntList_filter(IntList *self, JppFilterFn f){
__auto_type out=IntList_new ();
for(int64_t i =0 ;
i <self->len;
i ++){
if(f (self->items[i ]))IntList_push (&out ,self->items[i ]);
}
return out ;
}
typedef struct StringList StringList;
struct StringList {
    String* items;
    int64_t len;
    int64_t cap;
};
StringList StringList_new(void){
StringList l ={
(String *)calloc (16 ,sizeof (String )),0 ,16 }
;
return l ;
}
void StringList_push(StringList *self, char* val){
if(self->len>=self->cap){
self->cap=self->cap?self->cap*2 :16 ;
self->items=(String *)realloc (self->items,(size_t )self->cap*sizeof (String ));
}
self->items[self->len++]=String_from (val );
}
String StringList_get(StringList *self, int64_t idx){
if(idx <0 ||idx >=self->len)return String_from ("");
return self->items[idx ];
}
typedef struct Map Map;
struct Map {
    char* keys[256];
    char* vals[256];
    int64_t len;
};
Map Map_new(void){
Map m ;
memset (&m ,0 ,sizeof (Map ));
return m ;
}
void Map_set(Map *self, char* k, char* v){
for(int64_t i =0 ;
i <self->len;
i ++){
if(strcmp (self->keys[i ],k )==0 ){
free (self->vals[i ]);
self->vals[i ]=strdup (v );
return ;
}
}
if(self->len<256 ){
self->keys[self->len]=strdup (k );
self->vals[self->len]=strdup (v );
self->len++;
}
}
char* Map_get(Map *self, char* k){
for(int64_t i =0 ;
i <self->len;
i ++){
if(strcmp (self->keys[i ],k )==0 )return self->vals[i ];
}
return "";
}
bool Map_has(Map *self, char* k){
for(int64_t i =0 ;
i <self->len;
i ++){
if(strcmp (self->keys[i ],k )==0 )return true ;
}
return false ;
}
typedef struct Result Result;
struct Result {
    bool is_ok;
    char* value;
    char* error;
};
Result ok(char* val){
Result r ={
true ,val ?strdup (val ):strdup (""),""}
;
return r ;
}
Result err(char* msg){
Result r ={
false ,"",msg ?strdup (msg ):strdup ("error")}
;
return r ;
}
char* sdp_try(Result r){
if(!r .is_ok ){
fprintf (stderr ,"error: %s\n",r .error );
exit (1 );
}
return r .value ;
}
Result file_read(char* path){
FILE *f =fopen (path ,"rb");
if(!f )return err ("cannot open file");
fseek (f ,0 ,SEEK_END );
long sz =ftell (f );
fseek (f ,0 ,SEEK_SET );
char *buf =(char *)malloc ((size_t )sz +1 );
fread (buf ,1 ,(size_t )sz ,f );
buf [sz ]='\0' ;
fclose (f );
return ok (buf );
}
bool file_write(char* path, char* content){
unlink (path );
FILE *f =fopen (path ,"wb");
if(!f )return false ;
fwrite (content ,1 ,strlen (content ),f );
fclose (f );
return true ;
}
String sh(char* cmd){
FILE *p =popen (cmd ,"r");
if(!p )return String_from ("");
char *out =(char *)calloc (65536 ,1 );
size_t total =0 ;
size_t n =0 ;
while((n =fread (out +total ,1 ,1024 ,p ))>0 &&total +n <65535 ){
total +=n ;
}
pclose (p );
String s ={
out ,(int64_t )total }
;
return s ;
}
static int sdp_argc =0 ;
static char **sdp_argv =NULL ;
bool args_flag(char* name){
for(int i =1 ;
i <sdp_argc ;
i ++){
if(strcmp (sdp_argv [i ],name )==0 )return true ;
}
return false ;
}
char* args_opt(char* name, char* fallback){
for(int i =1 ;
i +1 <sdp_argc ;
i ++){
if(strcmp (sdp_argv [i ],name )==0 )return sdp_argv [i +1 ];
}
return fallback ;
}
int64_t time_now_ms(void){
struct timespec ts ;
clock_gettime (CLOCK_MONOTONIC ,&ts );
return (int64_t )ts .tv_sec *1000 +(int64_t )ts .tv_nsec /1000000 ;
}
void time_sleep_ms(int64_t ms){
usleep ((useconds_t )(ms *1000 ));
}
bool regex_match(char* pattern, char* text){
regex_t re ;
if(regcomp (&re ,pattern ,REG_EXTENDED |REG_NOSUB )!=0 )return false ;
int rc =regexec (&re ,text ,0 ,NULL ,0 );
regfree (&re );
return rc ==0 ;
}
Map json_parse(char* raw){
Map m =Map_new ();
if(!raw )return m ;
char *p =raw ;
while(*p ){
char *k1 =strchr (p ,'"' );
if(!k1 )break ;
char *k2 =strchr (k1 +1 ,'"' );
if(!k2 )break ;
char key [128 ]={
0 }
;
size_t klen =(size_t )(k2 -(k1 +1 ));
if(klen >=sizeof (key ))klen =sizeof (key )-1 ;
memcpy (key ,k1 +1 ,klen );
char *colon =strchr (k2 +1 ,':' );
if(!colon )break ;
p =colon +1 ;
while(*p ==' ' ||*p =='\t' ||*p =='\n' )p ++;
char val [512 ]={
0 }
;
if(*p =='"' ){
char *v2 =strchr (p +1 ,'"' );
if(!v2 )break ;
size_t vlen =(size_t )(v2 -(p +1 ));
if(vlen >=sizeof (val ))vlen =sizeof (val )-1 ;
memcpy (val ,p +1 ,vlen );
p =v2 +1 ;
}
else {
size_t vi =0 ;
while(*p &&*p !=',' &&*p !=125 &&*p !='\n' &&vi <sizeof (val )-1 ){
val [vi ++]=*p ++;
}
}
Map_set (&m ,key ,val );
}
return m ;
}
String json_stringify(Map m){
char buf [8192 ];
strcpy (buf ,"\x7b");
for(int64_t i =0 ;
i <m .len ;
i ++){
char pair [512 ];
snprintf (pair ,sizeof (pair ),"%s\"%s\":\"%s\"",i >0 ?",":"",m .keys [i ],m .vals [i ]);
strncat (buf ,pair ,sizeof (buf )-strlen (buf )-2 );
}
strcat (buf ,"\x7d");
return String_from (buf );
}
String http_get(char* url){
char cmd [1024 ];
snprintf (cmd ,sizeof (cmd ),"curl -fsSL \"%s\"",url );
return sh (cmd );
}
String http_post(char* url, char* body){
char cmd [2048 ];
snprintf (cmd ,sizeof (cmd ),"curl -fsSL -X POST -H 'Content-Type: application/json' -d '%s' \"%s\"",body ,url );
return sh (cmd );
}
typedef struct Channel Channel;
struct Channel {
    int64_t queue[256];
    int64_t head;
    int64_t tail;
    pthread_mutex_t lock;
};
Channel Channel_new(void){
Channel ch ;
memset (&ch ,0 ,sizeof (Channel ));
pthread_mutex_init (&ch .lock ,NULL );
return ch ;
}
void Channel_send(Channel *self, int64_t val){
pthread_mutex_lock (&self->lock);
self->queue[self->tail%256 ]=val ;
self->tail++;
pthread_mutex_unlock (&self->lock);
}
int64_t Channel_recv(Channel *self){
while(true ){
pthread_mutex_lock (&self->lock);
if(self->head<self->tail){
int64_t v =self->queue[self->head%256 ];
self->head++;
pthread_mutex_unlock (&self->lock);
return v ;
}
pthread_mutex_unlock (&self->lock);
usleep (100 );
}
}
int64_t os_alloc_rw(int64_t size){
return (int64_t )(uintptr_t )mmap (0 ,(size_t )size ,PROT_READ |PROT_WRITE ,MAP_PRIVATE |MAP_ANONYMOUS ,-1 ,0 );
}
int64_t os_make_exec(int64_t ptr, int64_t size){
int64_t rc =(int64_t )mprotect ((void *)ptr ,(size_t )size ,PROT_READ |PROT_EXEC );
#if defined(__aarch64__) || defined(__arm__)
__builtin___clear_cache ((char *)ptr ,(char *)(ptr +size ));
#endif
return rc ;
}
int64_t os_call_jit(int64_t fn_ptr, int64_t regs_ptr){
typedef int64_t (*JitTraceFn )(int64_t *);
JitTraceFn f =(JitTraceFn )fn_ptr ;
return f ((int64_t *)regs_ptr );
}
int64_t mem_u8_at(int64_t ptr, int64_t off){
return (int64_t )(((uint8_t *)ptr )[off ]);
}
void mem_set_u8(int64_t ptr, int64_t off, int64_t val){
((uint8_t *)ptr )[off ]=(uint8_t )(val &0xFF );
}
int64_t mem_i64_at(int64_t ptr, int64_t idx){
return ((int64_t *)ptr )[idx ];
}
void mem_set_i64(int64_t ptr, int64_t idx, int64_t val){
((int64_t *)ptr )[idx ]=val ;
}
typedef struct Arena Arena;
struct Arena {
    int64_t base;
    int64_t cur;
    int64_t end;
};
Arena Arena_new(int64_t size){
int64_t mem =os_alloc_rw (size );
Arena a ={
mem ,mem ,mem +size }
;
return a ;
}
int64_t Arena_alloc(Arena *self, int64_t size){
int64_t aligned =(size +7 )&~(int64_t )7 ;
if(self->cur+aligned >self->end){
int64_t slab_sz =aligned >1048576 ?aligned :1048576 ;
int64_t mem =os_alloc_rw (slab_sz );
self->base=mem ;
self->cur=mem ;
self->end=mem +slab_sz ;
}
int64_t p =self->cur;
self->cur=self->cur+aligned ;
return p ;
}
int64_t Arena_save(Arena *self){
return self->cur;
}
void Arena_restore(Arena *self, int64_t mark){
self->cur=mark ;
}
void Arena_reset(Arena *self){
self->cur=self->base;
}
typedef struct ByteBuf ByteBuf;
struct ByteBuf {
    uint8_t* data;
    int64_t len;
    int64_t cap;
};
ByteBuf ByteBuf_new(int64_t cap){
ByteBuf b ={
(uint8_t *)malloc ((size_t )cap ),0 ,cap }
;
return b ;
}
ByteBuf ByteBuf_from_raw(int64_t ptr, int64_t len){
ByteBuf b ={
(uint8_t *)ptr ,len ,len }
;
return b ;
}
void ByteBuf_ensure(ByteBuf *self, int64_t extra){
if(self->len+extra >self->cap){
if(self->len+extra >8388608 ){
fprintf (stderr ,"ByteBuf >8MB limit\n");
exit (1 );
}
self->cap=(self->cap+extra )*2 ;
self->data=(uint8_t *)realloc (self->data,(size_t )self->cap);
}
}
void ByteBuf_u8(ByteBuf *self, int64_t v){
ByteBuf_ensure (self,1 );
self->data[self->len++]=(uint8_t )(v &0xFF );
}
void ByteBuf_u16_le(ByteBuf *self, int64_t v){
ByteBuf_u8 (self,v &0xFF );
ByteBuf_u8 (self,(v >>8 )&0xFF );
}
void ByteBuf_u32_le(ByteBuf *self, int64_t v){
ByteBuf_u16_le (self,v &0xFFFF );
ByteBuf_u16_le (self,(v >>16 )&0xFFFF );
}
void ByteBuf_u64_le(ByteBuf *self, int64_t v){
ByteBuf_u32_le (self,v &(int64_t )0xFFFFFFFF );
ByteBuf_u32_le (self,(v >>32 )&(int64_t )0xFFFFFFFF );
}
void ByteBuf_patch_u32_le(ByteBuf *self, int64_t off, int64_t v){
self->data[off +0 ]=(uint8_t )(v &0xFF );
self->data[off +1 ]=(uint8_t )((v >>8 )&0xFF );
self->data[off +2 ]=(uint8_t )((v >>16 )&0xFF );
self->data[off +3 ]=(uint8_t )((v >>24 )&0xFF );
}
int64_t ByteBuf_get_u8(ByteBuf *self, int64_t off){
return (int64_t )self->data[off ];
}
int64_t ByteBuf_get_u16_le(ByteBuf *self, int64_t off){
return (int64_t )self->data[off ]|((int64_t )self->data[off +1 ]<<8 );
}
int64_t ByteBuf_get_u32_le(ByteBuf *self, int64_t off){
return (int64_t )self->data[off ]|((int64_t )self->data[off +1 ]<<8 )|((int64_t )self->data[off +2 ]<<16 )|((int64_t )self->data[off +3 ]<<24 );
}
int64_t ByteBuf_get_u16_be(ByteBuf *self, int64_t off){
return ((int64_t )self->data[off ]<<8 )|(int64_t )self->data[off +1 ];
}
int64_t ByteBuf_get_i16_be(ByteBuf *self, int64_t off){
int64_t v =ByteBuf_get_u16_be (self,off );
return v >=32768 ?v -65536 :v ;
}
int64_t ByteBuf_get_u32_be(ByteBuf *self, int64_t off){
return ((int64_t )self->data[off ]<<24 )|((int64_t )self->data[off +1 ]<<16 )|((int64_t )self->data[off +2 ]<<8 )|(int64_t )self->data[off +3 ];
}
bool ByteBuf_write_exec(ByteBuf *self, char* path){
unlink (path );
FILE *f =fopen (path ,"wb");
if(!f )return false ;
fwrite (self->data,1 ,(size_t )self->len,f );
fclose (f );
chmod (path ,0755 );
return true ;
}
void x64_rex(ByteBuf* b, int64_t w, int64_t r, int64_t x, int64_t base){
ByteBuf_u8 (b ,0x40 |((w &1 )<<3 )|((r &1 )<<2 )|((x &1 )<<1 )|(base &1 ));
}
void x64_modrm(ByteBuf* b, int64_t m, int64_t reg, int64_t rm){
ByteBuf_u8 (b ,((m &3 )<<6 )|((reg &7 )<<3 )|(rm &7 ));
}
void x64_push(ByteBuf* b, int64_t r){
if(r >=8 )x64_rex (b ,0 ,0 ,0 ,1 );
ByteBuf_u8 (b ,0x50 +(r &7 ));
}
void x64_pop(ByteBuf* b, int64_t r){
if(r >=8 )x64_rex (b ,0 ,0 ,0 ,1 );
ByteBuf_u8 (b ,0x58 +(r &7 ));
}
void x64_mov_rr(ByteBuf* b, int64_t dst, int64_t src){
x64_rex (b ,1 ,src >>3 ,0 ,dst >>3 );
ByteBuf_u8 (b ,0x89 );
x64_modrm (b ,3 ,src ,dst );
}
void x64_mov_r_imm32(ByteBuf* b, int64_t dst, int64_t imm){
x64_rex (b ,1 ,0 ,0 ,dst >>3 );
ByteBuf_u8 (b ,0xC7 );
x64_modrm (b ,3 ,0 ,dst );
ByteBuf_u32_le (b ,imm );
}
void x64_mov_r_imm64(ByteBuf* b, int64_t dst, int64_t imm){
if(imm >=-2147483648 &&imm <=2147483647 )x64_mov_r_imm32 (b ,dst ,imm );
else {
x64_rex (b ,1 ,0 ,0 ,dst >>3 );
ByteBuf_u8 (b ,0xB8 +(dst &7 ));
ByteBuf_u64_le (b ,imm );
}
}
void x64_mov_r_mem(ByteBuf* b, int64_t dst, int64_t base, int64_t disp){
x64_rex (b ,1 ,dst >>3 ,0 ,base >>3 );
ByteBuf_u8 (b ,0x8B );
x64_modrm (b ,2 ,dst ,base );
if((base &7 )==4 )ByteBuf_u8 (b ,0x24 );
ByteBuf_u32_le (b ,disp );
}
void x64_mov_mem_r(ByteBuf* b, int64_t base, int64_t disp, int64_t src){
x64_rex (b ,1 ,src >>3 ,0 ,base >>3 );
ByteBuf_u8 (b ,0x89 );
x64_modrm (b ,2 ,src ,base );
if((base &7 )==4 )ByteBuf_u8 (b ,0x24 );
ByteBuf_u32_le (b ,disp );
}
void x64_add_rr(ByteBuf* b, int64_t d, int64_t s){
x64_rex (b ,1 ,s >>3 ,0 ,d >>3 );
ByteBuf_u8 (b ,0x01 );
x64_modrm (b ,3 ,s ,d );
}
void x64_sub_rr(ByteBuf* b, int64_t d, int64_t s){
x64_rex (b ,1 ,s >>3 ,0 ,d >>3 );
ByteBuf_u8 (b ,0x29 );
x64_modrm (b ,3 ,s ,d );
}
void x64_imul_rr(ByteBuf* b, int64_t d, int64_t s){
x64_rex (b ,1 ,d >>3 ,0 ,s >>3 );
ByteBuf_u8 (b ,0x0F );
ByteBuf_u8 (b ,0xAF );
x64_modrm (b ,3 ,d ,s );
}
void x64_and_rr(ByteBuf* b, int64_t d, int64_t s){
x64_rex (b ,1 ,s >>3 ,0 ,d >>3 );
ByteBuf_u8 (b ,0x21 );
x64_modrm (b ,3 ,s ,d );
}
void x64_or_rr(ByteBuf* b, int64_t d, int64_t s){
x64_rex (b ,1 ,s >>3 ,0 ,d >>3 );
ByteBuf_u8 (b ,0x09 );
x64_modrm (b ,3 ,s ,d );
}
void x64_xor_rr(ByteBuf* b, int64_t d, int64_t s){
x64_rex (b ,1 ,s >>3 ,0 ,d >>3 );
ByteBuf_u8 (b ,0x31 );
x64_modrm (b ,3 ,s ,d );
}
void x64_idiv_r(ByteBuf* b, int64_t s){
ByteBuf_u8 (b ,0x48 );
ByteBuf_u8 (b ,0x99 );
x64_rex (b ,1 ,0 ,0 ,s >>3 );
ByteBuf_u8 (b ,0xF7 );
x64_modrm (b ,3 ,7 ,s );
}
void x64_shl_cl(ByteBuf* b, int64_t d){
x64_rex (b ,1 ,0 ,0 ,d >>3 );
ByteBuf_u8 (b ,0xD3 );
x64_modrm (b ,3 ,4 ,d );
}
void x64_sar_cl(ByteBuf* b, int64_t d){
x64_rex (b ,1 ,0 ,0 ,d >>3 );
ByteBuf_u8 (b ,0xD3 );
x64_modrm (b ,3 ,7 ,d );
}
void x64_shl_imm(ByteBuf* b, int64_t d, int64_t imm){
x64_rex (b ,1 ,0 ,0 ,d >>3 );
ByteBuf_u8 (b ,0xC1 );
x64_modrm (b ,3 ,4 ,d );
ByteBuf_u8 (b ,imm );
}
void x64_add_mem_imm32(ByteBuf* b, int64_t base, int64_t disp, int64_t imm){
x64_rex (b ,1 ,0 ,0 ,base >>3 );
ByteBuf_u8 (b ,0x81 );
x64_modrm (b ,2 ,0 ,base );
if((base &7 )==4 )ByteBuf_u8 (b ,0x24 );
ByteBuf_u32_le (b ,disp );
ByteBuf_u32_le (b ,imm );
}
void x64_add_r_imm32(ByteBuf* b, int64_t d, int64_t imm){
x64_rex (b ,1 ,0 ,0 ,d >>3 );
ByteBuf_u8 (b ,0x81 );
x64_modrm (b ,3 ,0 ,d );
ByteBuf_u32_le (b ,imm );
}
void x64_sub_r_imm32(ByteBuf* b, int64_t d, int64_t imm){
x64_rex (b ,1 ,0 ,0 ,d >>3 );
ByteBuf_u8 (b ,0x81 );
x64_modrm (b ,3 ,5 ,d );
ByteBuf_u32_le (b ,imm );
}
void x64_cmp_rr(ByteBuf* b, int64_t l, int64_t r){
x64_rex (b ,1 ,r >>3 ,0 ,l >>3 );
ByteBuf_u8 (b ,0x39 );
x64_modrm (b ,3 ,r ,l );
}
void x64_cmp_r_imm32(ByteBuf* b, int64_t l, int64_t imm){
x64_rex (b ,1 ,0 ,0 ,l >>3 );
ByteBuf_u8 (b ,0x81 );
x64_modrm (b ,3 ,7 ,l );
ByteBuf_u32_le (b ,imm );
}
void x64_cmp_mem_imm32(ByteBuf* b, int64_t base, int64_t disp, int64_t imm){
x64_rex (b ,1 ,0 ,0 ,base >>3 );
ByteBuf_u8 (b ,0x81 );
x64_modrm (b ,2 ,7 ,base );
if((base &7 )==4 )ByteBuf_u8 (b ,0x24 );
ByteBuf_u32_le (b ,disp );
ByteBuf_u32_le (b ,imm );
}
void x64_setcc_rax(ByteBuf* b, int64_t cc){
ByteBuf_u8 (b ,0x0F );
ByteBuf_u8 (b ,cc );
ByteBuf_u8 (b ,0xC0 );
x64_rex (b ,1 ,0 ,0 ,0 );
ByteBuf_u8 (b ,0x0F );
ByteBuf_u8 (b ,0xB6 );
ByteBuf_u8 (b ,0xC0 );
}
int64_t x64_lea_rip(ByteBuf* b, int64_t dst){
x64_rex (b ,1 ,dst >>3 ,0 ,0 );
ByteBuf_u8 (b ,0x8D );
x64_modrm (b ,0 ,dst ,5 );
int64_t p =b ->len ;
ByteBuf_u32_le (b ,0 );
return p ;
}
void x64_lea_disp32(ByteBuf* b, int64_t d, int64_t base, int64_t disp){
x64_rex (b ,1 ,d >>3 ,0 ,base >>3 );
ByteBuf_u8 (b ,0x8D );
x64_modrm (b ,2 ,d ,base );
if((base &7 )==4 )ByteBuf_u8 (b ,0x24 );
ByteBuf_u32_le (b ,disp );
}
int64_t x64_jmp_rel32(ByteBuf* b){
ByteBuf_u8 (b ,0xE9 );
int64_t p =b ->len ;
ByteBuf_u32_le (b ,0 );
return p ;
}
int64_t x64_jz_rel32(ByteBuf* b){
ByteBuf_u8 (b ,0x0F );
ByteBuf_u8 (b ,0x84 );
int64_t p =b ->len ;
ByteBuf_u32_le (b ,0 );
return p ;
}
int64_t x64_jnz_rel32(ByteBuf* b){
ByteBuf_u8 (b ,0x0F );
ByteBuf_u8 (b ,0x85 );
int64_t p =b ->len ;
ByteBuf_u32_le (b ,0 );
return p ;
}
int64_t x64_ja_rel32(ByteBuf* b){
ByteBuf_u8 (b ,0x0F );
ByteBuf_u8 (b ,0x87 );
int64_t p =b ->len ;
ByteBuf_u32_le (b ,0 );
return p ;
}
int64_t x64_jge_rel32(ByteBuf* b){
ByteBuf_u8 (b ,0x0F );
ByteBuf_u8 (b ,0x8D );
int64_t p =b ->len ;
ByteBuf_u32_le (b ,0 );
return p ;
}
int64_t x64_call_rel32(ByteBuf* b){
ByteBuf_u8 (b ,0xE8 );
int64_t p =b ->len ;
ByteBuf_u32_le (b ,0 );
return p ;
}
void x64_syscall(ByteBuf* b){
ByteBuf_u8 (b ,0x0F );
ByteBuf_u8 (b ,0x05 );
}
void x64_ret(ByteBuf* b){
ByteBuf_u8 (b ,0xC3 );
}
void a64_insn(ByteBuf* b, int64_t w){
ByteBuf_u32_le (b ,w );
}
void a64_movz(ByteBuf* b, int64_t rd, int64_t imm16, int64_t hw){
a64_insn (b ,(int64_t )0xD2800000 |((hw &3 )<<21 )|((imm16 &0xFFFF )<<5 )|(rd &31 ));
}
void a64_movk(ByteBuf* b, int64_t rd, int64_t imm16, int64_t hw){
a64_insn (b ,(int64_t )0xF2800000 |((hw &3 )<<21 )|((imm16 &0xFFFF )<<5 )|(rd &31 ));
}
void a64_movn(ByteBuf* b, int64_t rd, int64_t imm16, int64_t hw){
a64_insn (b ,(int64_t )0x92800000 |((hw &3 )<<21 )|((imm16 &0xFFFF )<<5 )|(rd &31 ));
}
void a64_mov_imm64(ByteBuf* b, int64_t rd, int64_t imm){
if(imm <0 &&imm >=-65536 ){
a64_movn (b ,rd ,(~imm )&0xFFFF ,0 );
return ;
}
a64_movz (b ,rd ,imm &0xFFFF ,0 );
if((imm >>16 )!=0 )a64_movk (b ,rd ,(imm >>16 )&0xFFFF ,1 );
if((imm >>32 )!=0 )a64_movk (b ,rd ,(imm >>32 )&0xFFFF ,2 );
if((imm >>48 )!=0 )a64_movk (b ,rd ,(imm >>48 )&0xFFFF ,3 );
}
void a64_mov_rr(ByteBuf* b, int64_t rd, int64_t rm){
a64_insn (b ,(int64_t )0xAA0003E0 |((rm &31 )<<16 )|(rd &31 ));
}
void a64_adr(ByteBuf* b, int64_t rd, int64_t byte_off){
a64_insn (b ,(int64_t )0x10000000 |((byte_off &3 )<<29 )|(((byte_off >>2 )&0x7FFFF )<<5 )|(rd &31 ));
}
void a64_add_rrr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a64_insn (b ,(int64_t )0x8B000000 |((rm &31 )<<16 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_sub_rrr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a64_insn (b ,(int64_t )0xCB000000 |((rm &31 )<<16 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_mul_rrr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a64_insn (b ,(int64_t )0x9B007C00 |((rm &31 )<<16 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_sdiv_rrr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a64_insn (b ,(int64_t )0x9AC00C00 |((rm &31 )<<16 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_msub(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm, int64_t ra){
a64_insn (b ,(int64_t )0x9B008000 |((rm &31 )<<16 )|((ra &31 )<<10 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_and_rrr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a64_insn (b ,(int64_t )0x8A000000 |((rm &31 )<<16 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_orr_rrr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a64_insn (b ,(int64_t )0xAA000000 |((rm &31 )<<16 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_eor_rrr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a64_insn (b ,(int64_t )0xCA000000 |((rm &31 )<<16 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_lsl_rrr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a64_insn (b ,(int64_t )0x9AC02000 |((rm &31 )<<16 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_asr_rrr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a64_insn (b ,(int64_t )0x9AC02800 |((rm &31 )<<16 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_add_imm(ByteBuf* b, int64_t rd, int64_t rn, int64_t imm12){
a64_insn (b ,(int64_t )0x91000000 |((imm12 &0xFFF )<<10 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_sub_imm(ByteBuf* b, int64_t rd, int64_t rn, int64_t imm12){
a64_insn (b ,(int64_t )0xD1000000 |((imm12 &0xFFF )<<10 )|((rn &31 )<<5 )|(rd &31 ));
}
void a64_cmp_rr(ByteBuf* b, int64_t rn, int64_t rm){
a64_insn (b ,(int64_t )0xEB00001F |((rm &31 )<<16 )|((rn &31 )<<5 ));
}
void a64_cmp_imm(ByteBuf* b, int64_t rn, int64_t imm12){
a64_insn (b ,(int64_t )0xF100001F |((imm12 &0xFFF )<<10 )|((rn &31 )<<5 ));
}
void a64_cset(ByteBuf* b, int64_t rd, int64_t cond){
a64_insn (b ,(int64_t )0x9A9F07E0 |(((cond ^1 )&15 )<<12 )|(rd &31 ));
}
void a64_ldr(ByteBuf* b, int64_t rt, int64_t rn, int64_t byte_off){
a64_insn (b ,(int64_t )0xF9400000 |(((byte_off /8 )&0xFFF )<<10 )|((rn &31 )<<5 )|(rt &31 ));
}
void a64_str(ByteBuf* b, int64_t rt, int64_t rn, int64_t byte_off){
a64_insn (b ,(int64_t )0xF9000000 |(((byte_off /8 )&0xFFF )<<10 )|((rn &31 )<<5 )|(rt &31 ));
}
void a64_ldrb(ByteBuf* b, int64_t rt, int64_t rn){
a64_insn (b ,(int64_t )0x39400000 |((rn &31 )<<5 )|(rt &31 ));
}
void a64_strb(ByteBuf* b, int64_t rt, int64_t rn){
a64_insn (b ,(int64_t )0x39000000 |((rn &31 )<<5 )|(rt &31 ));
}
void a64_b(ByteBuf* b, int64_t byte_off){
a64_insn (b ,(int64_t )0x14000000 |((byte_off /4 )&0x3FFFFFF ));
}
void a64_bl(ByteBuf* b, int64_t byte_off){
a64_insn (b ,(int64_t )0x94000000 |((byte_off /4 )&0x3FFFFFF ));
}
void a64_b_cond(ByteBuf* b, int64_t cond, int64_t byte_off){
a64_insn (b ,(int64_t )0x54000000 |(((byte_off /4 )&0x7FFFF )<<5 )|(cond &15 ));
}
void a64_svc0(ByteBuf* b){
a64_insn (b ,(int64_t )0xD4000001 );
}
void a64_ret(ByteBuf* b){
a64_insn (b ,(int64_t )0xD65F03C0 );
}
bool emit_elf64_binary(ByteBuf* code, int64_t e_machine, char* out_path){
int64_t entry_off =232 ;
int64_t raw_end =entry_off +code ->len ;
int64_t pad =(8 -(raw_end %8 ))%8 ;
int64_t hash_off =raw_end +pad ;
int64_t str_off =hash_off +16 ;
int64_t sym_off =str_off +8 ;
int64_t dyn_off =sym_off +24 ;
int64_t shstr_off =dyn_off +96 ;
int64_t shdr_off =shstr_off +16 ;
int64_t total_sz =shdr_off +256 ;
ByteBuf elf =ByteBuf_new (total_sz +16 );
ByteBuf_u32_le (&elf ,(int64_t )0x464C457F );
ByteBuf_u8 (&elf ,2 );
ByteBuf_u8 (&elf ,1 );
ByteBuf_u8 (&elf ,1 );
ByteBuf_u8 (&elf ,0 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u16_le (&elf ,3 );
ByteBuf_u16_le (&elf ,e_machine );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u64_le (&elf ,entry_off );
ByteBuf_u64_le (&elf ,64 );
ByteBuf_u64_le (&elf ,shdr_off );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u16_le (&elf ,64 );
ByteBuf_u16_le (&elf ,56 );
ByteBuf_u16_le (&elf ,3 );
ByteBuf_u16_le (&elf ,64 );
ByteBuf_u16_le (&elf ,4 );
ByteBuf_u16_le (&elf ,1 );
ByteBuf_u32_le (&elf ,6 );
ByteBuf_u32_le (&elf ,4 );
ByteBuf_u64_le (&elf ,64 );
ByteBuf_u64_le (&elf ,64 );
ByteBuf_u64_le (&elf ,64 );
ByteBuf_u64_le (&elf ,168 );
ByteBuf_u64_le (&elf ,168 );
ByteBuf_u64_le (&elf ,8 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,5 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u64_le (&elf ,total_sz );
ByteBuf_u64_le (&elf ,total_sz );
ByteBuf_u64_le (&elf ,0x4000 );
ByteBuf_u32_le (&elf ,2 );
ByteBuf_u32_le (&elf ,4 );
ByteBuf_u64_le (&elf ,dyn_off );
ByteBuf_u64_le (&elf ,dyn_off );
ByteBuf_u64_le (&elf ,dyn_off );
ByteBuf_u64_le (&elf ,96 );
ByteBuf_u64_le (&elf ,96 );
ByteBuf_u64_le (&elf ,8 );
for(int64_t i =0 ;
i <code ->len ;
i ++)ByteBuf_u8 (&elf ,code ->data [i ]);
for(int64_t i =0 ;
i <pad ;
i ++)ByteBuf_u8 (&elf ,0 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u64_le (&elf ,4 );
ByteBuf_u64_le (&elf ,hash_off );
ByteBuf_u64_le (&elf ,5 );
ByteBuf_u64_le (&elf ,str_off );
ByteBuf_u64_le (&elf ,6 );
ByteBuf_u64_le (&elf ,sym_off );
ByteBuf_u64_le (&elf ,10 );
ByteBuf_u64_le (&elf ,8 );
ByteBuf_u64_le (&elf ,11 );
ByteBuf_u64_le (&elf ,24 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u8 (&elf ,0 );
ByteBuf_u8 (&elf ,46 );
ByteBuf_u8 (&elf ,115 );
ByteBuf_u8 (&elf ,104 );
ByteBuf_u8 (&elf ,115 );
ByteBuf_u8 (&elf ,116 );
ByteBuf_u8 (&elf ,114 );
ByteBuf_u8 (&elf ,116 );
ByteBuf_u8 (&elf ,97 );
ByteBuf_u8 (&elf ,98 );
for(int64_t i =0 ;
i <6 ;
i ++)ByteBuf_u8 (&elf ,0 );
for(int64_t i =0 ;
i <8 ;
i ++)ByteBuf_u64_le (&elf ,0 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,3 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u64_le (&elf ,shstr_off );
ByteBuf_u64_le (&elf ,16 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u64_le (&elf ,1 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,3 );
ByteBuf_u64_le (&elf ,2 );
ByteBuf_u64_le (&elf ,str_off );
ByteBuf_u64_le (&elf ,str_off );
ByteBuf_u64_le (&elf ,8 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u64_le (&elf ,1 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,6 );
ByteBuf_u64_le (&elf ,2 );
ByteBuf_u64_le (&elf ,dyn_off );
ByteBuf_u64_le (&elf ,dyn_off );
ByteBuf_u64_le (&elf ,96 );
ByteBuf_u32_le (&elf ,2 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u64_le (&elf ,8 );
ByteBuf_u64_le (&elf ,16 );
bool ok_w =ByteBuf_write_exec (&elf ,out_path );
free (elf .data );
return ok_w ;
}
typedef struct NatTok NatTok;
struct NatTok {
    int64_t kind;
    char text[128];
    int64_t ival;
    int64_t line;
};
typedef struct NatVal NatVal;
struct NatVal {
    int64_t is_const;
    int64_t cval;
};
typedef struct NatComp NatComp;
struct NatComp {
    NatTok* toks;
    int64_t cnt;
    int64_t pos;
    bool is_arm;
    bool is_win64;
    ByteBuf code;
    ByteBuf rodata;
    int64_t str_patch_off[1024];
    int64_t str_patch_end[1024];
    int64_t str_ro_off[1024];
    int64_t str_cnt;
    char fn_names[256][64];
    int64_t fn_offs[256];
    int64_t fn_cnt;
    int64_t call_patch_off[4096];
    char call_target_fn[4096][64];
    int64_t call_cnt;
    char loc_names[256][64];
    int64_t loc_is_str[256];
    int64_t loc_cnt;
    int64_t ret_patches[64];
    int64_t ret_cnt;
    int64_t defer_pos[16];
    int64_t defer_cnt;
    int64_t win_iat_off[128];
    int64_t win_iat_slot[128];
    int64_t win_iat_cnt;
    int64_t print_i64_off;
    int64_t print_str_off;
};
int64_t nat_tokenize(char* src, NatTok* toks){
int64_t p =0 ;
int64_t n =0 ;
int64_t line =1 ;
while(src [p ]&&n <65530 ){
char c =src [p ];
if(c ==' ' ||c =='\t' ||c =='\r' ){
p ++;
continue ;
}
if(c =='\n' ){
line ++;
p ++;
continue ;
}
if(c =='/' &&src [p +1 ]=='/' ){
while(src [p ]&&src [p ]!='\n' )p ++;
continue ;
}
if(c =='#' ){
while(src [p ]&&src [p ]!='\n' )p ++;
continue ;
}
NatTok t ;
memset (&t ,0 ,sizeof (NatTok ));
t .line =line ;
if(c =='\'' ){
p ++;
int64_t cv =(int64_t )(uint8_t )src [p ++];
if(cv =='\\' ){
char e =src [p ++];
if(e =='n' )cv =10 ;
else if(e =='t' )cv =9 ;
else if(e =='r' )cv =13 ;
else if(e =='0' )cv =0 ;
else cv =(int64_t )(uint8_t )e ;
}
if(src [p ]=='\'' )p ++;
t .kind =2 ;
t .ival =cv ;
toks [n ++]=t ;
continue ;
}
if(c =='"' ){
p ++;
int64_t k =0 ;
while(src [p ]&&src [p ]!='"' &&k <126 ){
if(src [p ]=='\\' &&src [p +1 ]=='n' ){
t .text [k ++]='\n' ;
p +=2 ;
continue ;
}
if(src [p ]=='\\' &&src [p +1 ]=='0' ){
t .text [k ++]=0 ;
p +=2 ;
continue ;
}
if(src [p ]=='\\' &&src [p +1 ]){
p ++;
}
t .text [k ++]=src [p ++];
}
if(src [p ]=='"' )p ++;
t .kind =3 ;
toks [n ++]=t ;
continue ;
}
if(isdigit ((unsigned char )c )){
int64_t k =0 ;
if(c =='0' &&(src [p +1 ]=='x' ||src [p +1 ]=='X' )){
t .text [k ++]=src [p ++];
t .text [k ++]=src [p ++];
while(isxdigit ((unsigned char )src [p ])&&k <126 )t .text [k ++]=src [p ++];
t .ival =(int64_t )strtoll (t .text ,0 ,16 );
}
else {
while(isdigit ((unsigned char )src [p ])&&k <126 )t .text [k ++]=src [p ++];
t .ival =(int64_t )strtoll (t .text ,0 ,10 );
}
t .kind =2 ;
toks [n ++]=t ;
continue ;
}
if(isalpha ((unsigned char )c )||c =='_' ){
int64_t k =0 ;
while((isalnum ((unsigned char )src [p ])||src [p ]=='_' )&&k <126 )t .text [k ++]=src [p ++];
if(strcmp (t .text ,"true")==0 ){
t .kind =2 ;
t .ival =1 ;
}
else if(strcmp (t .text ,"false")==0 ){
t .kind =2 ;
t .ival =0 ;
}
else t .kind =1 ;
toks [n ++]=t ;
continue ;
}
t .kind =4 ;
t .text [0 ]=c ;
t .text [1 ]='\0' ;
p ++;
char nx =src [p ];
if((c =='=' &&nx =='=' )||(c =='!' &&nx =='=' )||(c =='<' &&nx =='=' )||(c =='>' &&nx =='=' )||(c =='<' &&nx =='<' )||(c =='>' &&nx =='>' )||(c =='&' &&nx =='&' )||(c =='|' &&nx =='|' )||(c =='.' &&nx =='.' )||(c =='-' &&nx =='>' )){
t .text [1 ]=nx ;
t .text [2 ]='\0' ;
p ++;
}
toks [n ++]=t ;
}
NatTok eof ;
memset (&eof ,0 ,sizeof (NatTok ));
eof .line =line ;
toks [n ]=eof ;
return n ;
}
bool nc_is(NatComp* nc, char* s){
return nc ->pos <nc ->cnt &&nc ->toks [nc ->pos ].kind !=3 &&strcmp (nc ->toks [nc ->pos ].text ,s )==0 ;
}
bool nc_eat(NatComp* nc, char* s){
if(nc_is (nc ,s )){
nc ->pos ++;
return true ;
}
return false ;
}
int64_t nc_find_loc(NatComp* nc, char* name){
for(int64_t i =nc ->loc_cnt -1 ;
i >=0 ;
i --)if(strcmp (nc ->loc_names [i ],name )==0 )return i ;
return -1 ;
}
int64_t nc_add_loc(NatComp* nc, char* name){
int64_t ex =nc_find_loc (nc ,name );
if(ex >=0 )return ex ;
int64_t idx =nc ->loc_cnt ++;
strncpy (nc ->loc_names [idx ],name ,63 );
nc ->loc_is_str [idx ]=0 ;
return idx ;
}
void nc_emit_load_loc(NatComp* nc, int64_t dst, int64_t idx){
if(nc ->is_arm ){
if(idx <7 )a64_mov_rr (&nc ->code ,dst ,19 +idx );
else a64_ldr (&nc ->code ,dst ,29 ,80 +(idx -7 )*8 );
}
else {
if(idx ==0 )x64_mov_rr (&nc ->code ,dst ,3 );
else if(idx ==1 )x64_mov_rr (&nc ->code ,dst ,13 );
else x64_mov_r_mem (&nc ->code ,dst ,5 ,-(24 +(idx -2 )*8 ));
}
}
void nc_emit_store_loc(NatComp* nc, int64_t idx, int64_t sr){
if(nc ->is_arm ){
if(idx <7 )a64_mov_rr (&nc ->code ,19 +idx ,sr );
else a64_str (&nc ->code ,sr ,29 ,80 +(idx -7 )*8 );
}
else {
if(idx ==0 )x64_mov_rr (&nc ->code ,3 ,sr );
else if(idx ==1 )x64_mov_rr (&nc ->code ,13 ,sr );
else x64_mov_mem_r (&nc ->code ,5 ,-(24 +(idx -2 )*8 ),sr );
}
}
void nc_emit_materialize(NatComp* nc, NatVal v, int64_t reg){
if(v .is_const !=0 ){
if(nc ->is_arm )a64_mov_imm64 (&nc ->code ,reg ,v .cval );
else x64_mov_r_imm64 (&nc ->code ,reg ,v .cval );
}
}
void nc_push_x0(NatComp* nc){
if(nc ->is_arm ){
a64_sub_imm (&nc ->code ,31 ,31 ,16 );
a64_str (&nc ->code ,0 ,31 ,0 );
}
else x64_push (&nc ->code ,0 );
}
void nc_pop_x0(NatComp* nc){
if(nc ->is_arm ){
a64_ldr (&nc ->code ,0 ,31 ,0 );
a64_add_imm (&nc ->code ,31 ,31 ,16 );
}
else x64_pop (&nc ->code ,0 );
}
bool nc_is_lit_leaf(NatComp* nc){
if(nc ->toks [nc ->pos ].kind !=2 )return false ;
char *nx =nc ->toks [nc ->pos +1 ].text ;
if(strcmp (nx ,"*")==0 ||strcmp (nx ,"/")==0 ||strcmp (nx ,"%")==0 ||strcmp (nx ,"+")==0 ||strcmp (nx ,"-")==0 ||strcmp (nx ,"<<")==0 ||strcmp (nx ,">>")==0 )return false ;
return true ;
}
void nc_emit_str_ptr(NatComp* nc, char* s, int64_t reg){
int64_t slen =(int64_t )strlen (s );
int64_t ro_off =nc ->rodata .len ;
for(int64_t k =0 ;
k <slen ;
k ++)ByteBuf_u8 (&nc ->rodata ,(int64_t )s [k ]);
ByteBuf_u8 (&nc ->rodata ,0 );
if(nc ->is_arm ){
nc ->str_patch_off [nc ->str_cnt ]=nc ->code .len ;
nc ->str_ro_off [nc ->str_cnt ]=ro_off ;
nc ->str_patch_end [nc ->str_cnt ++]=reg ;
a64_adr (&nc ->code ,reg ,0 );
}
else {
int64_t lp =x64_lea_rip (&nc ->code ,reg );
nc ->str_patch_off [nc ->str_cnt ]=lp ;
nc ->str_patch_end [nc ->str_cnt ]=nc ->code .len ;
nc ->str_ro_off [nc ->str_cnt ++]=ro_off ;
}
}
void nc_win_call(NatComp* nc, int64_t slot){
ByteBuf_u8 (&nc ->code ,0xFF );
ByteBuf_u8 (&nc ->code ,0x15 );
nc ->win_iat_off [nc ->win_iat_cnt ]=nc ->code .len ;
nc ->win_iat_slot [nc ->win_iat_cnt ++]=slot ;
ByteBuf_u32_le (&nc ->code ,0 );
}
NatVal nc_parse_expr(NatComp* nc);
int64_t nc_emit_call_args(NatComp* nc){
int64_t argc =0 ;
while(!nc_is (nc ,")")&&nc ->pos <nc ->cnt ){
int64_t op =nc ->pos ;
NatVal av =nc_parse_expr (nc );
nc_emit_materialize (nc ,av ,0 );
nc_push_x0 (nc );
argc ++;
nc_eat (nc ,",");
if(nc ->pos ==op ){
fprintf (stderr ,"parse err near %s line %lld\n",nc ->toks [op ].text ,(long long )nc ->toks [op ].line );
break ;
}
}
nc_eat (nc ,")");
for(int64_t a =argc -1 ;
a >=0 ;
a --){
if(nc ->is_arm ){
a64_ldr (&nc ->code ,a ,31 ,0 );
a64_add_imm (&nc ->code ,31 ,31 ,16 );
}
else {
int64_t xr [6 ]={
7 ,6 ,2 ,1 ,8 ,9 }
;
x64_pop (&nc ->code ,xr [a ]);
}
}
return argc ;
}
NatVal nc_parse_primary(NatComp* nc){
NatTok t =nc ->toks [nc ->pos ];
if(t .kind ==2 ){
nc ->pos ++;
NatVal v ={
1 ,t .ival }
;
return v ;
}
if(t .kind ==3 ){
nc ->pos ++;
nc_emit_str_ptr (nc ,t .text ,0 );
NatVal v ={
0 ,0 }
;
return v ;
}
if(nc_eat (nc ,"(")){
NatVal v =nc_parse_expr (nc );
nc_eat (nc ,")");
return v ;
}
if(t .kind ==1 ){
nc ->pos ++;
if(strcmp (t .text ,"arena_alloc")==0 &&nc_eat (nc ,"(")){
NatVal sz =nc_parse_expr (nc );
nc_eat (nc ,")");
if(nc ->is_arm ){
if(sz .is_const !=0 )a64_mov_imm64 (&nc ->code ,1 ,(sz .cval +7 )&~(int64_t )7 );
else {
a64_add_imm (&nc ->code ,0 ,0 ,7 );
a64_mov_imm64 (&nc ->code ,1 ,~(int64_t )7 );
a64_and_rrr (&nc ->code ,1 ,0 ,1 );
}
a64_mov_rr (&nc ->code ,0 ,27 );
a64_add_rrr (&nc ->code ,2 ,27 ,1 );
a64_cmp_rr (&nc ->code ,2 ,28 );
a64_b_cond (&nc ->code ,8 ,8 );
a64_mov_rr (&nc ->code ,27 ,2 );
}
else {
if(sz .is_const !=0 )x64_mov_r_imm64 (&nc ->code ,1 ,(sz .cval +7 )&~(int64_t )7 );
else {
x64_add_r_imm32 (&nc ->code ,0 ,7 );
x64_mov_r_imm64 (&nc ->code ,1 ,~(int64_t )7 );
x64_and_rr (&nc ->code ,0 ,1 );
x64_mov_rr (&nc ->code ,1 ,0 );
}
x64_mov_rr (&nc ->code ,0 ,14 );
x64_mov_rr (&nc ->code ,2 ,14 );
x64_add_rr (&nc ->code ,2 ,1 );
x64_cmp_rr (&nc ->code ,2 ,15 );
int64_t jp =x64_ja_rel32 (&nc ->code );
x64_mov_rr (&nc ->code ,14 ,2 );
ByteBuf_patch_u32_le (&nc ->code ,jp ,nc ->code .len -(jp +4 ));
}
NatVal v ={
0 ,0 }
;
return v ;
}
if(strcmp (t .text ,"sys_argc")==0 &&nc_eat (nc ,"(")){
nc_eat (nc ,")");
if(nc ->is_arm )a64_ldr (&nc ->code ,0 ,26 ,0 );
else x64_mov_r_mem (&nc ->code ,0 ,12 ,0 );
NatVal v ={
0 ,0 }
;
return v ;
}
if(strcmp (t .text ,"sys_argv")==0 &&nc_eat (nc ,"(")){
nc_emit_call_args (nc );
if(nc ->is_arm ){
a64_add_imm (&nc ->code ,0 ,0 ,1 );
a64_movz (&nc ->code ,1 ,3 ,0 );
a64_lsl_rrr (&nc ->code ,0 ,0 ,1 );
a64_add_rrr (&nc ->code ,0 ,26 ,0 );
a64_ldr (&nc ->code ,0 ,0 ,0 );
}
else {
x64_add_r_imm32 (&nc ->code ,7 ,1 );
x64_shl_imm (&nc ->code ,7 ,3 );
x64_add_rr (&nc ->code ,7 ,12 );
x64_mov_r_mem (&nc ->code ,0 ,7 ,0 );
}
NatVal v ={
0 ,0 }
;
return v ;
}
if(strcmp (t .text ,"sys_time_ms")==0 &&nc_eat (nc ,"(")){
nc_eat (nc ,")");
if(nc ->is_arm ){
a64_sub_imm (&nc ->code ,31 ,31 ,16 );
a64_movz (&nc ->code ,0 ,1 ,0 );
a64_add_imm (&nc ->code ,1 ,31 ,0 );
a64_movz (&nc ->code ,8 ,113 ,0 );
a64_svc0 (&nc ->code );
a64_ldr (&nc ->code ,0 ,31 ,0 );
a64_ldr (&nc ->code ,1 ,31 ,8 );
a64_add_imm (&nc ->code ,31 ,31 ,16 );
a64_mov_imm64 (&nc ->code ,2 ,1000 );
a64_mul_rrr (&nc ->code ,0 ,0 ,2 );
a64_mov_imm64 (&nc ->code ,2 ,1000000 );
a64_sdiv_rrr (&nc ->code ,1 ,1 ,2 );
a64_add_rrr (&nc ->code ,0 ,0 ,1 );
}
else if(nc ->is_win64 ){
x64_sub_r_imm32 (&nc ->code ,4 ,32 );
nc_win_call (nc ,4 );
x64_add_r_imm32 (&nc ->code ,4 ,32 );
}
else {
x64_sub_r_imm32 (&nc ->code ,4 ,16 );
x64_mov_r_imm32 (&nc ->code ,7 ,1 );
x64_mov_rr (&nc ->code ,6 ,4 );
x64_mov_r_imm32 (&nc ->code ,0 ,228 );
x64_syscall (&nc ->code );
x64_mov_r_mem (&nc ->code ,0 ,4 ,0 );
x64_mov_r_mem (&nc ->code ,1 ,4 ,8 );
x64_add_r_imm32 (&nc ->code ,4 ,16 );
x64_mov_r_imm64 (&nc ->code ,2 ,1000 );
x64_imul_rr (&nc ->code ,0 ,2 );
x64_push (&nc ->code ,0 );
x64_mov_rr (&nc ->code ,0 ,1 );
x64_mov_r_imm64 (&nc ->code ,2 ,1000000 );
x64_idiv_r (&nc ->code ,2 );
x64_pop (&nc ->code ,2 );
x64_add_rr (&nc ->code ,0 ,2 );
}
NatVal v ={
0 ,0 }
;
return v ;
}
if((strcmp (t .text ,"sys_open")==0 ||strcmp (t .text ,"sys_read")==0 ||strcmp (t .text ,"sys_write")==0 ||strcmp (t .text ,"sys_close")==0 ||strcmp (t .text ,"sys_chmod")==0 )&&nc_eat (nc ,"(")){
nc_emit_call_args (nc );
if(nc ->is_arm ){
if(strcmp (t .text ,"sys_open")==0 ){
a64_mov_rr (&nc ->code ,3 ,2 );
a64_mov_rr (&nc ->code ,2 ,1 );
a64_mov_rr (&nc ->code ,1 ,0 );
a64_mov_imm64 (&nc ->code ,0 ,-100 );
a64_movz (&nc ->code ,8 ,56 ,0 );
}
else if(strcmp (t .text ,"sys_chmod")==0 ){
a64_movz (&nc ->code ,3 ,0 ,0 );
a64_mov_rr (&nc ->code ,2 ,1 );
a64_mov_rr (&nc ->code ,1 ,0 );
a64_mov_imm64 (&nc ->code ,0 ,-100 );
a64_movz (&nc ->code ,8 ,53 ,0 );
}
else a64_movz (&nc ->code ,8 ,strcmp (t .text ,"sys_write")==0 ?64 :(strcmp (t .text ,"sys_read")==0 ?63 :57 ),0 );
a64_svc0 (&nc ->code );
}
else {
int64_t nr =3 ;
if(strcmp (t .text ,"sys_open")==0 )nr =2 ;
else if(strcmp (t .text ,"sys_write")==0 )nr =1 ;
else if(strcmp (t .text ,"sys_read")==0 )nr =0 ;
else if(strcmp (t .text ,"sys_chmod")==0 )nr =90 ;
x64_mov_r_imm32 (&nc ->code ,0 ,nr );
x64_syscall (&nc ->code );
}
NatVal v ={
0 ,0 }
;
return v ;
}
if((strcmp (t .text ,"mem_get64")==0 ||strcmp (t .text ,"mem_get8")==0 ||strcmp (t .text ,"mem_put64")==0 ||strcmp (t .text ,"mem_put8")==0 )&&nc_eat (nc ,"(")){
nc_emit_call_args (nc );
if(nc ->is_arm ){
if(strcmp (t .text ,"mem_get64")==0 ){
a64_movz (&nc ->code ,3 ,3 ,0 );
a64_lsl_rrr (&nc ->code ,1 ,1 ,3 );
a64_add_rrr (&nc ->code ,0 ,0 ,1 );
a64_ldr (&nc ->code ,0 ,0 ,0 );
}
else if(strcmp (t .text ,"mem_get8")==0 ){
a64_add_rrr (&nc ->code ,0 ,0 ,1 );
a64_ldrb (&nc ->code ,0 ,0 );
}
else if(strcmp (t .text ,"mem_put64")==0 ){
a64_movz (&nc ->code ,3 ,3 ,0 );
a64_lsl_rrr (&nc ->code ,1 ,1 ,3 );
a64_add_rrr (&nc ->code ,0 ,0 ,1 );
a64_str (&nc ->code ,2 ,0 ,0 );
}
else {
a64_add_rrr (&nc ->code ,0 ,0 ,1 );
a64_strb (&nc ->code ,2 ,0 );
}
}
else {
if(strcmp (t .text ,"mem_get64")==0 ){
x64_shl_imm (&nc ->code ,6 ,3 );
x64_add_rr (&nc ->code ,7 ,6 );
x64_mov_r_mem (&nc ->code ,0 ,7 ,0 );
}
else if(strcmp (t .text ,"mem_get8")==0 ){
x64_add_rr (&nc ->code ,7 ,6 );
ByteBuf_u8 (&nc ->code ,0x48 );
ByteBuf_u8 (&nc ->code ,0x0F );
ByteBuf_u8 (&nc ->code ,0xB6 );
ByteBuf_u8 (&nc ->code ,0x07 );
}
else if(strcmp (t .text ,"mem_put64")==0 ){
x64_shl_imm (&nc ->code ,6 ,3 );
x64_add_rr (&nc ->code ,7 ,6 );
x64_mov_mem_r (&nc ->code ,7 ,0 ,2 );
}
else {
x64_add_rr (&nc ->code ,7 ,6 );
ByteBuf_u8 (&nc ->code ,0x88 );
ByteBuf_u8 (&nc ->code ,0x17 );
}
}
NatVal v ={
0 ,0 }
;
return v ;
}
if(nc_eat (nc ,"(")){
nc_emit_call_args (nc );
strncpy (nc ->call_target_fn [nc ->call_cnt ],t .text ,63 );
if(nc ->is_arm ){
nc ->call_patch_off [nc ->call_cnt ]=nc ->code .len ;
a64_bl (&nc ->code ,0 );
}
else nc ->call_patch_off [nc ->call_cnt ]=x64_call_rel32 (&nc ->code );
nc ->call_cnt ++;
NatVal v ={
0 ,0 }
;
return v ;
}
int64_t idx =nc_find_loc (nc ,t .text );
if(idx >=0 )nc_emit_load_loc (nc ,0 ,idx );
if(nc_eat (nc ,"[")){
nc_push_x0 (nc );
NatVal iv =nc_parse_expr (nc );
nc_emit_materialize (nc ,iv ,0 );
nc_eat (nc ,"]");
if(nc ->is_arm ){
a64_movz (&nc ->code ,2 ,3 ,0 );
a64_lsl_rrr (&nc ->code ,1 ,0 ,2 );
a64_ldr (&nc ->code ,0 ,31 ,0 );
a64_add_imm (&nc ->code ,31 ,31 ,16 );
a64_add_rrr (&nc ->code ,0 ,0 ,1 );
a64_ldr (&nc ->code ,0 ,0 ,0 );
}
else {
x64_shl_imm (&nc ->code ,0 ,3 );
x64_pop (&nc ->code ,1 );
x64_add_rr (&nc ->code ,1 ,0 );
x64_mov_r_mem (&nc ->code ,0 ,1 ,0 );
}
}
NatVal v ={
0 ,0 }
;
return v ;
}
NatVal z ={
1 ,0 }
;
return z ;
}
NatVal nc_parse_unary(NatComp* nc){
if(nc_eat (nc ,"-")){
NatVal v =nc_parse_unary (nc );
if(v .is_const !=0 ){
v .cval =-v .cval ;
return v ;
}
if(nc ->is_arm )a64_sub_rrr (&nc ->code ,0 ,31 ,0 );
else {
x64_rex (&nc ->code ,1 ,0 ,0 ,0 );
ByteBuf_u8 (&nc ->code ,0xF7 );
x64_modrm (&nc ->code ,3 ,3 ,0 );
}
return v ;
}
if(nc_eat (nc ,"!")){
NatVal v =nc_parse_unary (nc );
if(v .is_const !=0 ){
v .cval =v .cval ==0 ?1 :0 ;
return v ;
}
if(nc ->is_arm ){
a64_cmp_imm (&nc ->code ,0 ,0 );
a64_cset (&nc ->code ,0 ,0 );
}
else {
x64_cmp_r_imm32 (&nc ->code ,0 ,0 );
x64_setcc_rax (&nc ->code ,0x94 );
}
return v ;
}
return nc_parse_primary (nc );
}
NatVal nc_emit_binop(NatComp* nc, char* op, NatVal lhs, NatVal rhs, bool pushed){
if(lhs .is_const !=0 &&rhs .is_const !=0 ){
int64_t a =lhs .cval ;
int64_t b =rhs .cval ;
int64_t r =0 ;
if(strcmp (op ,"+")==0 )r =a +b ;
else if(strcmp (op ,"-")==0 )r =a -b ;
else if(strcmp (op ,"*")==0 )r =a *b ;
else if(strcmp (op ,"/")==0 )r =b ?a /b :0 ;
else if(strcmp (op ,"%")==0 )r =b ?a %b :0 ;
else if(strcmp (op ,"&")==0 )r =a &b ;
else if(strcmp (op ,"|")==0 )r =a |b ;
else if(strcmp (op ,"^")==0 )r =a ^b ;
else if(strcmp (op ,"<<")==0 )r =a <<b ;
else if(strcmp (op ,">>")==0 )r =a >>b ;
else if(strcmp (op ,"==")==0 )r =(a ==b )?1 :0 ;
else if(strcmp (op ,"!=")==0 )r =(a !=b )?1 :0 ;
else if(strcmp (op ,"<")==0 )r =(a <b )?1 :0 ;
else if(strcmp (op ,"<=")==0 )r =(a <=b )?1 :0 ;
else if(strcmp (op ,">")==0 )r =(a >b )?1 :0 ;
else if(strcmp (op ,">=")==0 )r =(a >=b )?1 :0 ;
NatVal out ={
1 ,r }
;
return out ;
}
if(rhs .is_const !=0 ){
if(pushed )nc_pop_x0 (nc );
nc_emit_materialize (nc ,rhs ,1 );
}
else if(lhs .is_const !=0 ){
if(nc ->is_arm )a64_mov_rr (&nc ->code ,1 ,0 );
else x64_mov_rr (&nc ->code ,1 ,0 );
nc_emit_materialize (nc ,lhs ,0 );
}
else {
if(nc ->is_arm )a64_mov_rr (&nc ->code ,1 ,0 );
else x64_mov_rr (&nc ->code ,1 ,0 );
nc_pop_x0 (nc );
}
if(nc ->is_arm ){
if(strcmp (op ,"+")==0 )a64_add_rrr (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"-")==0 )a64_sub_rrr (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"*")==0 )a64_mul_rrr (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"/")==0 )a64_sdiv_rrr (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"%")==0 ){
a64_sdiv_rrr (&nc ->code ,2 ,0 ,1 );
a64_msub (&nc ->code ,0 ,2 ,1 ,0 );
}
else if(strcmp (op ,"&")==0 )a64_and_rrr (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"|")==0 )a64_orr_rrr (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"^")==0 )a64_eor_rrr (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"<<")==0 )a64_lsl_rrr (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,">>")==0 )a64_asr_rrr (&nc ->code ,0 ,0 ,1 );
else {
a64_cmp_rr (&nc ->code ,0 ,1 );
int64_t cc =0 ;
if(strcmp (op ,"!=")==0 )cc =1 ;
else if(strcmp (op ,"<")==0 )cc =0xB ;
else if(strcmp (op ,"<=")==0 )cc =0xD ;
else if(strcmp (op ,">")==0 )cc =0xC ;
else if(strcmp (op ,">=")==0 )cc =0xA ;
a64_cset (&nc ->code ,0 ,cc );
}
}
else {
if(strcmp (op ,"+")==0 )x64_add_rr (&nc ->code ,0 ,1 );
else if(strcmp (op ,"-")==0 )x64_sub_rr (&nc ->code ,0 ,1 );
else if(strcmp (op ,"*")==0 )x64_imul_rr (&nc ->code ,0 ,1 );
else if(strcmp (op ,"/")==0 )x64_idiv_r (&nc ->code ,1 );
else if(strcmp (op ,"%")==0 ){
x64_idiv_r (&nc ->code ,1 );
x64_mov_rr (&nc ->code ,0 ,2 );
}
else if(strcmp (op ,"&")==0 )x64_and_rr (&nc ->code ,0 ,1 );
else if(strcmp (op ,"|")==0 )x64_or_rr (&nc ->code ,0 ,1 );
else if(strcmp (op ,"^")==0 )x64_xor_rr (&nc ->code ,0 ,1 );
else if(strcmp (op ,"<<")==0 )x64_shl_cl (&nc ->code ,0 );
else if(strcmp (op ,">>")==0 )x64_sar_cl (&nc ->code ,0 );
else {
x64_cmp_rr (&nc ->code ,0 ,1 );
int64_t cc =0x94 ;
if(strcmp (op ,"!=")==0 )cc =0x95 ;
else if(strcmp (op ,"<")==0 )cc =0x9C ;
else if(strcmp (op ,"<=")==0 )cc =0x9E ;
else if(strcmp (op ,">")==0 )cc =0x9F ;
else if(strcmp (op ,">=")==0 )cc =0x9D ;
x64_setcc_rax (&nc ->code ,cc );
}
}
NatVal rt ={
0 ,0 }
;
return rt ;
}
NatVal nc_parse_mul(NatComp* nc){
NatVal l =nc_parse_unary (nc );
while(nc_is (nc ,"*")||nc_is (nc ,"/")||nc_is (nc ,"%")){
char op [4 ];
strcpy (op ,nc ->toks [nc ->pos ++].text );
bool p =false ;
if(l .is_const ==0 &&!nc_is_lit_leaf (nc )){
nc_push_x0 (nc );
p =true ;
}
l =nc_emit_binop (nc ,op ,l ,nc_parse_unary (nc ),p );
}
return l ;
}
NatVal nc_parse_add(NatComp* nc){
NatVal l =nc_parse_mul (nc );
while(nc_is (nc ,"+")||nc_is (nc ,"-")){
char op [4 ];
strcpy (op ,nc ->toks [nc ->pos ++].text );
bool p =false ;
if(l .is_const ==0 &&!nc_is_lit_leaf (nc )){
nc_push_x0 (nc );
p =true ;
}
l =nc_emit_binop (nc ,op ,l ,nc_parse_mul (nc ),p );
}
return l ;
}
NatVal nc_parse_bit(NatComp* nc){
NatVal l =nc_parse_add (nc );
while(nc_is (nc ,"&")||nc_is (nc ,"|")||nc_is (nc ,"^")||nc_is (nc ,"<<")||nc_is (nc ,">>")){
char op [4 ];
strcpy (op ,nc ->toks [nc ->pos ++].text );
bool p =false ;
if(l .is_const ==0 &&!nc_is_lit_leaf (nc )){
nc_push_x0 (nc );
p =true ;
}
l =nc_emit_binop (nc ,op ,l ,nc_parse_add (nc ),p );
}
return l ;
}
NatVal nc_parse_cmp(NatComp* nc){
NatVal l =nc_parse_bit (nc );
while(nc_is (nc ,"==")||nc_is (nc ,"!=")||nc_is (nc ,"<")||nc_is (nc ,"<=")||nc_is (nc ,">")||nc_is (nc ,">=")){
char op [4 ];
strcpy (op ,nc ->toks [nc ->pos ++].text );
bool p =false ;
if(l .is_const ==0 &&!nc_is_lit_leaf (nc )){
nc_push_x0 (nc );
p =true ;
}
l =nc_emit_binop (nc ,op ,l ,nc_parse_bit (nc ),p );
}
return l ;
}
int64_t nc_emit_cond_jump_false(NatComp* nc){
if(nc ->is_arm ){
a64_cmp_imm (&nc ->code ,0 ,0 );
int64_t p =nc ->code .len ;
a64_b_cond (&nc ->code ,0 ,0 );
return p ;
}
else {
x64_cmp_r_imm32 (&nc ->code ,0 ,0 );
return x64_jz_rel32 (&nc ->code );
}
}
void nc_patch_jump(NatComp* nc, int64_t patch_off, int64_t target_off){
if(nc ->is_arm ){
int64_t rel =(target_off -patch_off )/4 ;
uint32_t orig =(uint32_t )ByteBuf_get_u32_le (&nc ->code ,patch_off );
if((orig >>26 )==5 )ByteBuf_patch_u32_le (&nc ->code ,patch_off ,(int64_t )((uint32_t )0x14000000 |((uint32_t )rel &(uint32_t )0x03FFFFFF )));
else ByteBuf_patch_u32_le (&nc ->code ,patch_off ,(int64_t )((orig &(uint32_t )0xFF00001F )|(((uint32_t )rel &(uint32_t )0x7FFFF )<<5 )));
}
else ByteBuf_patch_u32_le (&nc ->code ,patch_off ,target_off -(patch_off +4 ));
}
NatVal nc_parse_and(NatComp* nc){
NatVal l =nc_parse_cmp (nc );
while(nc_eat (nc ,"&&")){
nc_emit_materialize (nc ,l ,0 );
int64_t jf =nc_emit_cond_jump_false (nc );
NatVal r =nc_parse_cmp (nc );
nc_emit_materialize (nc ,r ,0 );
if(nc ->is_arm ){
a64_cmp_imm (&nc ->code ,0 ,0 );
a64_cset (&nc ->code ,0 ,1 );
int64_t je =nc ->code .len ;
a64_b (&nc ->code ,0 );
nc_patch_jump (nc ,jf ,nc ->code .len );
a64_movz (&nc ->code ,0 ,0 ,0 );
nc_patch_jump (nc ,je ,nc ->code .len );
}
else {
x64_cmp_r_imm32 (&nc ->code ,0 ,0 );
x64_setcc_rax (&nc ->code ,0x95 );
int64_t je =x64_jmp_rel32 (&nc ->code );
nc_patch_jump (nc ,jf ,nc ->code .len );
x64_xor_rr (&nc ->code ,0 ,0 );
nc_patch_jump (nc ,je ,nc ->code .len );
}
l .is_const =0 ;
}
return l ;
}
NatVal nc_parse_expr(NatComp* nc){
NatVal l =nc_parse_and (nc );
while(nc_eat (nc ,"||")){
nc_emit_materialize (nc ,l ,0 );
int64_t jt =0 ;
if(nc ->is_arm ){
a64_cmp_imm (&nc ->code ,0 ,0 );
jt =nc ->code .len ;
a64_b_cond (&nc ->code ,1 ,0 );
}
else {
x64_cmp_r_imm32 (&nc ->code ,0 ,0 );
jt =x64_jnz_rel32 (&nc ->code );
}
NatVal r =nc_parse_and (nc );
nc_emit_materialize (nc ,r ,0 );
if(nc ->is_arm ){
a64_cmp_imm (&nc ->code ,0 ,0 );
a64_cset (&nc ->code ,0 ,1 );
int64_t je =nc ->code .len ;
a64_b (&nc ->code ,0 );
nc_patch_jump (nc ,jt ,nc ->code .len );
a64_movz (&nc ->code ,0 ,1 ,0 );
nc_patch_jump (nc ,je ,nc ->code .len );
}
else {
x64_cmp_r_imm32 (&nc ->code ,0 ,0 );
x64_setcc_rax (&nc ->code ,0x95 );
int64_t je =x64_jmp_rel32 (&nc ->code );
nc_patch_jump (nc ,jt ,nc ->code .len );
x64_mov_r_imm32 (&nc ->code ,0 ,1 );
nc_patch_jump (nc ,je ,nc ->code .len );
}
l .is_const =0 ;
}
return l ;
}
void nc_emit_say_str(NatComp* nc, char* s){
int64_t slen =(int64_t )strlen (s );
int64_t ro_off =nc ->rodata .len ;
for(int64_t k =0 ;
k <slen ;
k ++)ByteBuf_u8 (&nc ->rodata ,(int64_t )s [k ]);
ByteBuf_u8 (&nc ->rodata ,10 );
int64_t msg_len =slen +1 ;
if(nc ->is_arm ){
a64_movz (&nc ->code ,0 ,1 ,0 );
nc ->str_patch_off [nc ->str_cnt ]=nc ->code .len ;
nc ->str_ro_off [nc ->str_cnt ]=ro_off ;
nc ->str_patch_end [nc ->str_cnt ++]=1 ;
a64_adr (&nc ->code ,1 ,0 );
a64_mov_imm64 (&nc ->code ,2 ,msg_len );
a64_movz (&nc ->code ,8 ,64 ,0 );
a64_svc0 (&nc ->code );
}
else if(nc ->is_win64 ){
x64_sub_r_imm32 (&nc ->code ,4 ,40 );
x64_mov_r_imm32 (&nc ->code ,1 ,-11 );
nc_win_call (nc ,1 );
x64_mov_rr (&nc ->code ,1 ,0 );
int64_t lp =x64_lea_rip (&nc ->code ,2 );
nc ->str_patch_off [nc ->str_cnt ]=lp ;
nc ->str_patch_end [nc ->str_cnt ]=nc ->code .len ;
nc ->str_ro_off [nc ->str_cnt ++]=ro_off ;
x64_mov_r_imm32 (&nc ->code ,8 ,msg_len );
x64_lea_disp32 (&nc ->code ,9 ,4 ,32 );
x64_mov_r_imm32 (&nc ->code ,0 ,0 );
x64_mov_mem_r (&nc ->code ,4 ,32 ,0 );
nc_win_call (nc ,2 );
x64_add_r_imm32 (&nc ->code ,4 ,40 );
}
else {
x64_mov_r_imm32 (&nc ->code ,0 ,1 );
x64_mov_r_imm32 (&nc ->code ,7 ,1 );
int64_t lp =x64_lea_rip (&nc ->code ,6 );
nc ->str_patch_off [nc ->str_cnt ]=lp ;
nc ->str_patch_end [nc ->str_cnt ]=nc ->code .len ;
nc ->str_ro_off [nc ->str_cnt ++]=ro_off ;
x64_mov_r_imm32 (&nc ->code ,2 ,msg_len );
x64_syscall (&nc ->code );
}
}
void nc_parse_stmt(NatComp* nc);
void nc_parse_block(NatComp* nc);
void nc_emit_defers(NatComp* nc){
if(nc ->defer_cnt ==0 )return ;
int64_t sv =nc ->pos ;
for(int64_t d =nc ->defer_cnt -1 ;
d >=0 ;
d --){
nc ->pos =nc ->defer_pos [d ];
nc_parse_stmt (nc );
}
nc ->pos =sv ;
}
void nc_parse_stmt(NatComp* nc){
if(nc_eat (nc ,";"))return ;
if(nc_is (nc ,"\x7b")){
nc_parse_block (nc );
return ;
}
if(nc_eat (nc ,"defer")){
nc ->defer_pos [nc ->defer_cnt ++]=nc ->pos ;
while(nc ->pos <nc ->cnt &&!nc_eat (nc ,";"))nc ->pos ++;
return ;
}
if(nc_eat (nc ,"say_str")){
nc_eat (nc ,"(");
NatVal v =nc_parse_expr (nc );
nc_emit_materialize (nc ,v ,0 );
nc_eat (nc ,")");
nc_eat (nc ,";");
if(nc ->is_arm )a64_bl (&nc ->code ,nc ->print_str_off -nc ->code .len );
else {
x64_mov_rr (&nc ->code ,nc ->is_win64 ?1 :7 ,0 );
int64_t cp =x64_call_rel32 (&nc ->code );
ByteBuf_patch_u32_le (&nc ->code ,cp ,nc ->print_str_off -(cp +4 ));
}
return ;
}
if(nc_eat (nc ,"say")){
if(nc ->toks [nc ->pos ].kind ==3 )nc_emit_say_str (nc ,nc ->toks [nc ->pos ++].text );
else {
int64_t vi =(nc ->toks [nc ->pos ].kind ==1 )?nc_find_loc (nc ,nc ->toks [nc ->pos ].text ):-1 ;
bool is_s =(vi >=0 &&nc ->loc_is_str [vi ]!=0 );
NatVal v =nc_parse_expr (nc );
nc_emit_materialize (nc ,v ,0 );
int64_t tgt =is_s ?nc ->print_str_off :nc ->print_i64_off ;
if(nc ->is_arm )a64_bl (&nc ->code ,tgt -nc ->code .len );
else {
x64_mov_rr (&nc ->code ,nc ->is_win64 ?1 :7 ,0 );
int64_t cp =x64_call_rel32 (&nc ->code );
ByteBuf_patch_u32_le (&nc ->code ,cp ,tgt -(cp +4 ));
}
}
nc_eat (nc ,";");
return ;
}
if(nc_eat (nc ,"println")){
nc_eat (nc ,"(");
if(nc ->toks [nc ->pos ].kind ==3 )nc_emit_say_str (nc ,nc ->toks [nc ->pos ++].text );
else {
NatVal v =nc_parse_expr (nc );
nc_emit_materialize (nc ,v ,0 );
if(nc ->is_arm )a64_bl (&nc ->code ,nc ->print_i64_off -nc ->code .len );
else {
x64_mov_rr (&nc ->code ,nc ->is_win64 ?1 :7 ,0 );
int64_t cp =x64_call_rel32 (&nc ->code );
ByteBuf_patch_u32_le (&nc ->code ,cp ,nc ->print_i64_off -(cp +4 ));
}
}
nc_eat (nc ,")");
nc_eat (nc ,";");
return ;
}
if(nc_eat (nc ,"let")||nc_eat (nc ,"mut")){
nc_eat (nc ,"mut");
char vname [64 ];
strncpy (vname ,nc ->toks [nc ->pos ++].text ,63 );
if(nc_eat (nc ,":"))nc ->pos ++;
nc_eat (nc ,"=");
bool is_s =(nc ->toks [nc ->pos ].kind ==3 );
NatVal v =nc_parse_expr (nc );
nc_emit_materialize (nc ,v ,0 );
int64_t idx =nc_add_loc (nc ,vname );
nc ->loc_is_str [idx ]=is_s ?1 :0 ;
nc_emit_store_loc (nc ,idx ,0 );
nc_eat (nc ,";");
return ;
}
if(nc_eat (nc ,"return")){
if(!nc_is (nc ,";")&&!nc_is (nc ,"\x7d")){
NatVal v =nc_parse_expr (nc );
nc_emit_materialize (nc ,v ,0 );
}
nc_push_x0 (nc );
nc_emit_defers (nc );
nc_pop_x0 (nc );
nc ->ret_patches [nc ->ret_cnt ++]=nc ->is_arm ?nc ->code .len :x64_jmp_rel32 (&nc ->code );
if(nc ->is_arm )a64_b (&nc ->code ,0 );
nc_eat (nc ,";");
return ;
}
if(nc_eat (nc ,"if")){
NatVal cond =nc_parse_expr (nc );
nc_emit_materialize (nc ,cond ,0 );
int64_t fj =nc_emit_cond_jump_false (nc );
nc_parse_block (nc );
if(nc_eat (nc ,"else")){
int64_t ej =nc ->is_arm ?nc ->code .len :x64_jmp_rel32 (&nc ->code );
if(nc ->is_arm )a64_b (&nc ->code ,0 );
nc_patch_jump (nc ,fj ,nc ->code .len );
nc_parse_stmt (nc );
nc_patch_jump (nc ,ej ,nc ->code .len );
}
else nc_patch_jump (nc ,fj ,nc ->code .len );
return ;
}
if(nc_eat (nc ,"while")){
int64_t lt =nc ->code .len ;
NatVal cond =nc_parse_expr (nc );
nc_emit_materialize (nc ,cond ,0 );
int64_t ej =nc_emit_cond_jump_false (nc );
nc_parse_block (nc );
if(nc ->is_arm )a64_b (&nc ->code ,lt -nc ->code .len );
else {
int64_t jp =x64_jmp_rel32 (&nc ->code );
ByteBuf_patch_u32_le (&nc ->code ,jp ,lt -(jp +4 ));
}
nc_patch_jump (nc ,ej ,nc ->code .len );
return ;
}
if(nc_eat (nc ,"for")){
char ivar [64 ];
strncpy (ivar ,nc ->toks [nc ->pos ++].text ,63 );
nc_eat (nc ,"in");
NatVal sv =nc_parse_expr (nc );
nc_emit_materialize (nc ,sv ,0 );
int64_t ii =nc_add_loc (nc ,ivar );
nc_emit_store_loc (nc ,ii ,0 );
nc_eat (nc ,"..");
NatVal ev =nc_parse_expr (nc );
nc_emit_materialize (nc ,ev ,0 );
char en [64 ];
snprintf (en ,64 ,"__end_%lld",(long long )nc ->loc_cnt );
int64_t ei =nc_add_loc (nc ,en );
nc_emit_store_loc (nc ,ei ,0 );
int64_t lt =nc ->code .len ;
nc_emit_load_loc (nc ,0 ,ii );
nc_emit_load_loc (nc ,1 ,ei );
if(nc ->is_arm ){
a64_cmp_rr (&nc ->code ,0 ,1 );
a64_cset (&nc ->code ,0 ,0xB );
}
else {
x64_cmp_rr (&nc ->code ,0 ,1 );
x64_setcc_rax (&nc ->code ,0x9C );
}
int64_t ej =nc_emit_cond_jump_false (nc );
nc_parse_block (nc );
nc_emit_load_loc (nc ,0 ,ii );
if(nc ->is_arm )a64_add_imm (&nc ->code ,0 ,0 ,1 );
else x64_add_r_imm32 (&nc ->code ,0 ,1 );
nc_emit_store_loc (nc ,ii ,0 );
if(nc ->is_arm )a64_b (&nc ->code ,lt -nc ->code .len );
else {
int64_t jp =x64_jmp_rel32 (&nc ->code );
ByteBuf_patch_u32_le (&nc ->code ,jp ,lt -(jp +4 ));
}
nc_patch_jump (nc ,ej ,nc ->code .len );
return ;
}
if(nc ->toks [nc ->pos ].kind ==1 &&strcmp (nc ->toks [nc ->pos +1 ].text ,"[")==0 ){
char aname [64 ];
strncpy (aname ,nc ->toks [nc ->pos ].text ,63 );
nc ->pos +=2 ;
NatVal iv =nc_parse_expr (nc );
nc_emit_materialize (nc ,iv ,0 );
nc_push_x0 (nc );
nc_eat (nc ,"]");
nc_eat (nc ,"=");
NatVal val =nc_parse_expr (nc );
nc_emit_materialize (nc ,val ,0 );
int64_t aidx =nc_find_loc (nc ,aname );
if(nc ->is_arm ){
a64_ldr (&nc ->code ,1 ,31 ,0 );
a64_add_imm (&nc ->code ,31 ,31 ,16 );
a64_movz (&nc ->code ,2 ,3 ,0 );
a64_lsl_rrr (&nc ->code ,1 ,1 ,2 );
nc_emit_load_loc (nc ,2 ,aidx );
a64_add_rrr (&nc ->code ,1 ,2 ,1 );
a64_str (&nc ->code ,0 ,1 ,0 );
}
else {
x64_pop (&nc ->code ,1 );
x64_shl_imm (&nc ->code ,1 ,3 );
nc_emit_load_loc (nc ,2 ,aidx );
x64_add_rr (&nc ->code ,1 ,2 );
x64_mov_mem_r (&nc ->code ,1 ,0 ,0 );
}
nc_eat (nc ,";");
return ;
}
if(nc ->toks [nc ->pos ].kind ==1 &&strcmp (nc ->toks [nc ->pos +1 ].text ,"=")==0 ){
char vname [64 ];
strncpy (vname ,nc ->toks [nc ->pos ].text ,63 );
nc ->pos +=2 ;
NatVal v =nc_parse_expr (nc );
nc_emit_materialize (nc ,v ,0 );
int64_t idx =nc_find_loc (nc ,vname );
if(idx >=0 )nc_emit_store_loc (nc ,idx ,0 );
nc_eat (nc ,";");
return ;
}
nc_parse_expr (nc );
nc_eat (nc ,";");
}
void nc_parse_block(NatComp* nc){
nc_eat (nc ,"\x7b");
while(!nc_is (nc ,"\x7d")&&nc ->pos <nc ->cnt ){
int64_t op =nc ->pos ;
nc_parse_stmt (nc );
if(nc ->pos ==op )nc ->pos ++;
}
nc_eat (nc ,"\x7d");
}
void nc_emit_runtime_helpers(NatComp* nc){
nc ->print_i64_off =nc ->code .len ;
if(nc ->is_arm ){
a64_sub_imm (&nc ->code ,31 ,31 ,32 );
a64_add_imm (&nc ->code ,1 ,31 ,31 );
a64_movz (&nc ->code ,2 ,10 ,0 );
a64_strb (&nc ->code ,2 ,1 );
a64_movz (&nc ->code ,5 ,0 ,0 );
a64_cmp_imm (&nc ->code ,0 ,0 );
int64_t sn =nc ->code .len ;
a64_b_cond (&nc ->code ,0xA ,0 );
a64_movz (&nc ->code ,5 ,1 ,0 );
a64_sub_rrr (&nc ->code ,0 ,31 ,0 );
nc_patch_jump (nc ,sn ,nc ->code .len );
a64_movz (&nc ->code ,3 ,10 ,0 );
int64_t lt =nc ->code .len ;
a64_sub_imm (&nc ->code ,1 ,1 ,1 );
a64_sdiv_rrr (&nc ->code ,4 ,0 ,3 );
a64_msub (&nc ->code ,2 ,4 ,3 ,0 );
a64_add_imm (&nc ->code ,2 ,2 ,48 );
a64_strb (&nc ->code ,2 ,1 );
a64_mov_rr (&nc ->code ,0 ,4 );
a64_cmp_imm (&nc ->code ,0 ,0 );
a64_b_cond (&nc ->code ,1 ,lt -nc ->code .len );
a64_cmp_imm (&nc ->code ,5 ,0 );
int64_t sm =nc ->code .len ;
a64_b_cond (&nc ->code ,0 ,0 );
a64_sub_imm (&nc ->code ,1 ,1 ,1 );
a64_movz (&nc ->code ,2 ,45 ,0 );
a64_strb (&nc ->code ,2 ,1 );
nc_patch_jump (nc ,sm ,nc ->code .len );
a64_add_imm (&nc ->code ,2 ,31 ,32 );
a64_sub_rrr (&nc ->code ,2 ,2 ,1 );
a64_movz (&nc ->code ,0 ,1 ,0 );
a64_movz (&nc ->code ,8 ,64 ,0 );
a64_svc0 (&nc ->code );
a64_add_imm (&nc ->code ,31 ,31 ,32 );
a64_ret (&nc ->code );
}
else {
ByteBuf_u8 (&nc ->code ,0x48 );
ByteBuf_u8 (&nc ->code ,0x83 );
ByteBuf_u8 (&nc ->code ,0xEC );
ByteBuf_u8 (&nc ->code ,32 );
ByteBuf_u8 (&nc ->code ,0x48 );
ByteBuf_u8 (&nc ->code ,0x8D );
ByteBuf_u8 (&nc ->code ,0x4C );
ByteBuf_u8 (&nc ->code ,0x24 );
ByteBuf_u8 (&nc ->code ,31 );
ByteBuf_u8 (&nc ->code ,0xC6 );
ByteBuf_u8 (&nc ->code ,0x01 );
ByteBuf_u8 (&nc ->code ,10 );
x64_xor_rr (&nc ->code ,8 ,8 );
x64_mov_rr (&nc ->code ,0 ,nc ->is_win64 ?1 :7 );
x64_cmp_r_imm32 (&nc ->code ,0 ,0 );
int64_t sn =x64_jge_rel32 (&nc ->code );
x64_mov_r_imm32 (&nc ->code ,8 ,1 );
ByteBuf_u8 (&nc ->code ,0x48 );
ByteBuf_u8 (&nc ->code ,0xF7 );
ByteBuf_u8 (&nc ->code ,0xD8 );
ByteBuf_patch_u32_le (&nc ->code ,sn ,nc ->code .len -(sn +4 ));
x64_mov_r_imm32 (&nc ->code ,9 ,10 );
int64_t lt =nc ->code .len ;
ByteBuf_u8 (&nc ->code ,0x48 );
ByteBuf_u8 (&nc ->code ,0xFF );
ByteBuf_u8 (&nc ->code ,0xC9 );
x64_idiv_r (&nc ->code ,9 );
ByteBuf_u8 (&nc ->code ,0x80 );
ByteBuf_u8 (&nc ->code ,0xC2 );
ByteBuf_u8 (&nc ->code ,48 );
ByteBuf_u8 (&nc ->code ,0x88 );
ByteBuf_u8 (&nc ->code ,0x11 );
x64_cmp_r_imm32 (&nc ->code ,0 ,0 );
int64_t lj =x64_jnz_rel32 (&nc ->code );
ByteBuf_patch_u32_le (&nc ->code ,lj ,lt -(lj +4 ));
x64_cmp_r_imm32 (&nc ->code ,8 ,0 );
int64_t sm =x64_jz_rel32 (&nc ->code );
ByteBuf_u8 (&nc ->code ,0x48 );
ByteBuf_u8 (&nc ->code ,0xFF );
ByteBuf_u8 (&nc ->code ,0xC9 );
ByteBuf_u8 (&nc ->code ,0xC6 );
ByteBuf_u8 (&nc ->code ,0x01 );
ByteBuf_u8 (&nc ->code ,45 );
ByteBuf_patch_u32_le (&nc ->code ,sm ,nc ->code .len -(sm +4 ));
ByteBuf_u8 (&nc ->code ,0x48 );
ByteBuf_u8 (&nc ->code ,0x8D );
ByteBuf_u8 (&nc ->code ,0x54 );
ByteBuf_u8 (&nc ->code ,0x24 );
ByteBuf_u8 (&nc ->code ,32 );
x64_sub_rr (&nc ->code ,2 ,1 );
if(nc ->is_win64 ){
x64_push (&nc ->code ,1 );
x64_push (&nc ->code ,2 );
x64_sub_r_imm32 (&nc ->code ,4 ,48 );
x64_mov_r_imm32 (&nc ->code ,1 ,-11 );
nc_win_call (nc ,1 );
x64_mov_rr (&nc ->code ,1 ,0 );
x64_mov_r_mem (&nc ->code ,8 ,4 ,48 );
x64_mov_r_mem (&nc ->code ,2 ,4 ,56 );
x64_lea_disp32 (&nc ->code ,9 ,4 ,32 );
x64_mov_r_imm32 (&nc ->code ,0 ,0 );
x64_mov_mem_r (&nc ->code ,4 ,32 ,0 );
nc_win_call (nc ,2 );
x64_add_r_imm32 (&nc ->code ,4 ,64 );
}
else {
x64_mov_rr (&nc ->code ,6 ,1 );
x64_mov_r_imm32 (&nc ->code ,7 ,1 );
x64_mov_r_imm32 (&nc ->code ,0 ,1 );
x64_syscall (&nc ->code );
}
ByteBuf_u8 (&nc ->code ,0x48 );
ByteBuf_u8 (&nc ->code ,0x83 );
ByteBuf_u8 (&nc ->code ,0xC4 );
ByteBuf_u8 (&nc ->code ,32 );
x64_ret (&nc ->code );
}
nc ->print_str_off =nc ->code .len ;
if(nc ->is_arm ){
a64_mov_rr (&nc ->code ,1 ,0 );
a64_movz (&nc ->code ,2 ,0 ,0 );
int64_t sl =nc ->code .len ;
a64_add_rrr (&nc ->code ,3 ,1 ,2 );
a64_ldrb (&nc ->code ,4 ,3 );
a64_cmp_imm (&nc ->code ,4 ,0 );
int64_t se =nc ->code .len ;
a64_b_cond (&nc ->code ,0 ,0 );
a64_add_imm (&nc ->code ,2 ,2 ,1 );
a64_b (&nc ->code ,sl -nc ->code .len );
nc_patch_jump (nc ,se ,nc ->code .len );
a64_movz (&nc ->code ,0 ,1 ,0 );
a64_movz (&nc ->code ,8 ,64 ,0 );
a64_svc0 (&nc ->code );
a64_sub_imm (&nc ->code ,31 ,31 ,16 );
a64_movz (&nc ->code ,2 ,10 ,0 );
a64_strb (&nc ->code ,2 ,31 );
a64_movz (&nc ->code ,0 ,1 ,0 );
a64_add_imm (&nc ->code ,1 ,31 ,0 );
a64_movz (&nc ->code ,2 ,1 ,0 );
a64_movz (&nc ->code ,8 ,64 ,0 );
a64_svc0 (&nc ->code );
a64_add_imm (&nc ->code ,31 ,31 ,16 );
a64_ret (&nc ->code );
}
else if(nc ->is_win64 ){
x64_mov_rr (&nc ->code ,6 ,1 );
x64_xor_rr (&nc ->code ,2 ,2 );
int64_t sl =nc ->code .len ;
x64_mov_rr (&nc ->code ,0 ,6 );
x64_add_rr (&nc ->code ,0 ,2 );
ByteBuf_u8 (&nc ->code ,0x0F );
ByteBuf_u8 (&nc ->code ,0xB6 );
ByteBuf_u8 (&nc ->code ,0x00 );
x64_cmp_r_imm32 (&nc ->code ,0 ,0 );
int64_t se =x64_jz_rel32 (&nc ->code );
x64_add_r_imm32 (&nc ->code ,2 ,1 );
int64_t sb =x64_jmp_rel32 (&nc ->code );
ByteBuf_patch_u32_le (&nc ->code ,sb ,sl -(sb +4 ));
ByteBuf_patch_u32_le (&nc ->code ,se ,nc ->code .len -(se +4 ));
x64_push (&nc ->code ,6 );
x64_push (&nc ->code ,2 );
x64_sub_r_imm32 (&nc ->code ,4 ,48 );
x64_mov_r_imm32 (&nc ->code ,1 ,-11 );
nc_win_call (nc ,1 );
x64_mov_rr (&nc ->code ,1 ,0 );
x64_mov_r_mem (&nc ->code ,8 ,4 ,48 );
x64_mov_r_mem (&nc ->code ,2 ,4 ,56 );
x64_lea_disp32 (&nc ->code ,9 ,4 ,32 );
nc_win_call (nc ,2 );
x64_add_r_imm32 (&nc ->code ,4 ,64 );
x64_ret (&nc ->code );
}
else {
x64_mov_rr (&nc ->code ,6 ,7 );
x64_xor_rr (&nc ->code ,2 ,2 );
int64_t sl =nc ->code .len ;
x64_mov_rr (&nc ->code ,0 ,6 );
x64_add_rr (&nc ->code ,0 ,2 );
ByteBuf_u8 (&nc ->code ,0x0F );
ByteBuf_u8 (&nc ->code ,0xB6 );
ByteBuf_u8 (&nc ->code ,0x00 );
x64_cmp_r_imm32 (&nc ->code ,0 ,0 );
int64_t se =x64_jz_rel32 (&nc ->code );
x64_add_r_imm32 (&nc ->code ,2 ,1 );
int64_t sb =x64_jmp_rel32 (&nc ->code );
ByteBuf_patch_u32_le (&nc ->code ,sb ,sl -(sb +4 ));
ByteBuf_patch_u32_le (&nc ->code ,se ,nc ->code .len -(se +4 ));
x64_mov_r_imm32 (&nc ->code ,7 ,1 );
x64_mov_r_imm32 (&nc ->code ,0 ,1 );
x64_syscall (&nc ->code );
x64_sub_r_imm32 (&nc ->code ,4 ,16 );
ByteBuf_u8 (&nc ->code ,0xC6 );
ByteBuf_u8 (&nc ->code ,0x04 );
ByteBuf_u8 (&nc ->code ,0x24 );
ByteBuf_u8 (&nc ->code ,10 );
x64_mov_rr (&nc ->code ,6 ,4 );
x64_mov_r_imm32 (&nc ->code ,2 ,1 );
x64_mov_r_imm32 (&nc ->code ,7 ,1 );
x64_mov_r_imm32 (&nc ->code ,0 ,1 );
x64_syscall (&nc ->code );
x64_add_r_imm32 (&nc ->code ,4 ,16 );
x64_ret (&nc ->code );
}
}
void nc_emit_fn_prologue(NatComp* nc, int64_t param_cnt){
if(nc ->is_arm ){
a64_sub_imm (&nc ->code ,31 ,31 ,512 );
a64_str (&nc ->code ,29 ,31 ,0 );
a64_str (&nc ->code ,30 ,31 ,8 );
for(int64_t k =0 ;
k <7 ;
k ++)a64_str (&nc ->code ,19 +k ,31 ,16 +k *8 );
a64_add_imm (&nc ->code ,29 ,31 ,0 );
for(int64_t p =0 ;
p <param_cnt ;
p ++)nc_emit_store_loc (nc ,p ,p );
}
else {
x64_push (&nc ->code ,5 );
x64_mov_rr (&nc ->code ,5 ,4 );
x64_push (&nc ->code ,3 );
x64_push (&nc ->code ,13 );
x64_sub_r_imm32 (&nc ->code ,4 ,512 );
int64_t xr [6 ]={
7 ,6 ,2 ,1 ,8 ,9 }
;
for(int64_t p =0 ;
p <param_cnt ;
p ++)nc_emit_store_loc (nc ,p ,xr [p ]);
}
}
void nc_emit_fn_epilogue(NatComp* nc){
nc_push_x0 (nc );
nc_emit_defers (nc );
nc_pop_x0 (nc );
nc ->defer_cnt =0 ;
int64_t ep =nc ->code .len ;
for(int64_t i =0 ;
i <nc ->ret_cnt ;
i ++)nc_patch_jump (nc ,nc ->ret_patches [i ],ep );
nc ->ret_cnt =0 ;
if(nc ->is_arm ){
for(int64_t k =0 ;
k <7 ;
k ++)a64_ldr (&nc ->code ,19 +k ,31 ,16 +k *8 );
a64_ldr (&nc ->code ,29 ,31 ,0 );
a64_ldr (&nc ->code ,30 ,31 ,8 );
a64_add_imm (&nc ->code ,31 ,31 ,512 );
a64_ret (&nc ->code );
}
else {
x64_add_r_imm32 (&nc ->code ,4 ,512 );
x64_pop (&nc ->code ,13 );
x64_pop (&nc ->code ,3 );
x64_pop (&nc ->code ,5 );
x64_ret (&nc ->code );
}
}
bool native_compile_arm32 (char *src_path ,char *out_path );
bool native_compile_ex(char* src_path, char* out_path, char* arch, bool is_win64, ByteBuf* out_code, int64_t* out_iat_off, int64_t* out_iat_slot, int64_t* out_iat_cnt){
FILE *f =fopen (src_path ,"rb");
if(!f )return false ;
fseek (f ,0 ,SEEK_END );
long sz =ftell (f );
fseek (f ,0 ,SEEK_SET );
char *src =(char *)malloc ((size_t )sz +1 );
fread (src ,1 ,(size_t )sz ,f );
src [sz ]='\0' ;
fclose (f );
bool is_arm32 =(!is_win64 &&(strcmp (arch ,"armv7")==0 ||strcmp (arch ,"arm")==0 ||strcmp (arch ,"armv7l")==0 ||strcmp (arch ,"armv8l")==0 ));
#if defined(__arm__)
if(!is_win64 &&strcmp (arch ,"native")==0 )is_arm32 =true ;
#endif
if(is_arm32 )return native_compile_arm32 (src_path ,out_path );
bool is_arm =(!is_win64 &&(strcmp (arch ,"arm64")==0 ||strcmp (arch ,"aarch64")==0 ));
#if defined(__aarch64__)
if(!is_win64 &&strcmp (arch ,"native")==0 )is_arm =true ;
#endif
NatComp *nc =(NatComp *)calloc (1 ,sizeof (NatComp ));
nc ->toks =(NatTok *)calloc (65536 ,sizeof (NatTok ));
nc ->cnt =nat_tokenize (src ,nc ->toks );
nc ->is_arm =is_arm ;
nc ->is_win64 =is_win64 ;
nc ->code =ByteBuf_new (262144 );
nc ->rodata =ByteBuf_new (65536 );
if(is_arm ){
a64_add_imm (&nc ->code ,26 ,31 ,0 );
a64_movz (&nc ->code ,0 ,0 ,0 );
a64_movz (&nc ->code ,1 ,0x100 ,1 );
a64_movz (&nc ->code ,2 ,3 ,0 );
a64_movz (&nc ->code ,3 ,0x22 ,0 );
a64_movn (&nc ->code ,4 ,0 ,0 );
a64_movz (&nc ->code ,5 ,0 ,0 );
a64_movz (&nc ->code ,8 ,222 ,0 );
a64_svc0 (&nc ->code );
a64_mov_rr (&nc ->code ,27 ,0 );
a64_movz (&nc ->code ,1 ,0x100 ,1 );
a64_add_rrr (&nc ->code ,28 ,0 ,1 );
nc ->call_patch_off [0 ]=nc ->code .len ;
strcpy (nc ->call_target_fn [0 ],"main");
nc ->call_cnt =1 ;
a64_bl (&nc ->code ,0 );
a64_movz (&nc ->code ,8 ,93 ,0 );
a64_svc0 (&nc ->code );
}
else if(is_win64 ){
x64_sub_r_imm32 (&nc ->code ,4 ,40 );
x64_xor_rr (&nc ->code ,1 ,1 );
x64_mov_r_imm32 (&nc ->code ,2 ,0x1000000 );
x64_mov_r_imm32 (&nc ->code ,8 ,0x3000 );
x64_mov_r_imm32 (&nc ->code ,9 ,4 );
nc_win_call (nc ,3 );
x64_mov_rr (&nc ->code ,14 ,0 );
x64_lea_disp32 (&nc ->code ,15 ,0 ,0x1000000 );
nc ->call_patch_off [0 ]=x64_call_rel32 (&nc ->code );
strcpy (nc ->call_target_fn [0 ],"main");
nc ->call_cnt =1 ;
x64_mov_rr (&nc ->code ,1 ,0 );
nc_win_call (nc ,0 );
}
else {
x64_mov_rr (&nc ->code ,12 ,4 );
x64_mov_r_imm32 (&nc ->code ,0 ,9 );
x64_xor_rr (&nc ->code ,7 ,7 );
x64_mov_r_imm32 (&nc ->code ,6 ,0x1000000 );
x64_mov_r_imm32 (&nc ->code ,2 ,3 );
x64_mov_r_imm32 (&nc ->code ,10 ,0x22 );
x64_mov_r_imm64 (&nc ->code ,8 ,-1 );
x64_xor_rr (&nc ->code ,9 ,9 );
x64_syscall (&nc ->code );
x64_mov_rr (&nc ->code ,14 ,0 );
x64_lea_disp32 (&nc ->code ,15 ,0 ,0x1000000 );
nc ->call_patch_off [0 ]=x64_call_rel32 (&nc ->code );
strcpy (nc ->call_target_fn [0 ],"main");
nc ->call_cnt =1 ;
x64_mov_rr (&nc ->code ,7 ,0 );
x64_mov_r_imm32 (&nc ->code ,0 ,60 );
x64_syscall (&nc ->code );
}
nc_emit_runtime_helpers (nc );
bool has_fn =false ;
for(int64_t k =0 ;
k <nc ->cnt ;
k ++)if(strcmp (nc ->toks [k ].text ,"fn")==0 )has_fn =true ;
if(!has_fn ){
strcpy (nc ->fn_names [nc ->fn_cnt ],"main");
nc ->fn_offs [nc ->fn_cnt ++]=nc ->code .len ;
nc_emit_fn_prologue (nc ,0 );
while(nc ->pos <nc ->cnt ){
if(nc_eat (nc ,"import")){
while(nc ->pos <nc ->cnt &&!nc_eat (nc ,";")&&nc ->toks [nc ->pos ].line ==nc ->toks [nc ->pos -1 ].line )nc ->pos ++;
continue ;
}
int64_t op =nc ->pos ;
nc_parse_stmt (nc );
if(nc ->pos ==op )nc ->pos ++;
}
if(is_arm )a64_movz (&nc ->code ,0 ,0 ,0 );
else x64_xor_rr (&nc ->code ,0 ,0 );
nc_emit_fn_epilogue (nc );
}
else {
while(nc ->pos <nc ->cnt ){
if(nc_eat (nc ,"import")){
while(nc ->pos <nc ->cnt &&!nc_eat (nc ,";")&&nc ->toks [nc ->pos ].line ==nc ->toks [nc ->pos -1 ].line )nc ->pos ++;
continue ;
}
if(nc_eat (nc ,"fn")){
char fname [64 ];
strncpy (fname ,nc ->toks [nc ->pos ++].text ,63 );
int64_t pcnt =0 ;
nc_eat (nc ,"(");
char pnames [16 ][64 ];
while(!nc_is (nc ,")")&&nc ->pos <nc ->cnt ){
strncpy (pnames [pcnt ++],nc ->toks [nc ->pos ++].text ,63 );
if(nc_eat (nc ,":"))nc ->pos ++;
nc_eat (nc ,",");
}
nc_eat (nc ,")");
if(nc_eat (nc ,"->"))nc ->pos ++;
if(nc_eat (nc ,";"))continue ;
strcpy (nc ->fn_names [nc ->fn_cnt ],fname );
nc ->fn_offs [nc ->fn_cnt ++]=nc ->code .len ;
nc ->loc_cnt =0 ;
nc ->ret_cnt =0 ;
nc ->defer_cnt =0 ;
for(int64_t pi =0 ;
pi <pcnt ;
pi ++)nc_add_loc (nc ,pnames [pi ]);
nc_emit_fn_prologue (nc ,pcnt );
nc_parse_block (nc );
nc_emit_fn_epilogue (nc );
}
else nc ->pos ++;
}
}
for(int64_t c =0 ;
c <nc ->call_cnt ;
c ++){
int64_t toff =0 ;
for(int64_t fi =0 ;
fi <nc ->fn_cnt ;
fi ++)if(strcmp (nc ->fn_names [fi ],nc ->call_target_fn [c ])==0 ){
toff =nc ->fn_offs [fi ];
break ;
}
int64_t poff =nc ->call_patch_off [c ];
if(is_arm )ByteBuf_patch_u32_le (&nc ->code ,poff ,(int64_t )((uint32_t )0x94000000 |((uint32_t )((toff -poff )/4 )&(uint32_t )0x03FFFFFF )));
else ByteBuf_patch_u32_le (&nc ->code ,poff ,toff -(poff +4 ));
}
int64_t ro_base =nc ->code .len ;
for(int64_t i =0 ;
i <nc ->rodata .len ;
i ++)ByteBuf_u8 (&nc ->code ,nc ->rodata .data [i ]);
for(int64_t i =0 ;
i <nc ->str_cnt ;
i ++){
int64_t target =ro_base +nc ->str_ro_off [i ];
if(is_arm ){
int64_t ioff =nc ->str_patch_off [i ];
int64_t reg =nc ->str_patch_end [i ];
int64_t rel =target -ioff ;
ByteBuf_patch_u32_le (&nc ->code ,ioff ,(int64_t )0x10000000 |((rel &3 )<<29 )|(((rel >>2 )&0x7FFFF )<<5 )|(reg &31 ));
}
else ByteBuf_patch_u32_le (&nc ->code ,nc ->str_patch_off [i ],target -nc ->str_patch_end [i ]);
}
fprintf (stderr ,"[native stats] toks=%lld fns=%lld calls=%lld strs=%lld code=%lldB\n",(long long )nc ->cnt ,(long long )nc ->fn_cnt ,(long long )nc ->call_cnt ,(long long )nc ->str_cnt ,(long long )nc ->code .len );
bool res =true ;
if(is_win64 ){
*out_code =nc ->code ;
*out_iat_cnt =nc ->win_iat_cnt ;
for(int64_t i =0 ;
i <nc ->win_iat_cnt ;
i ++){
out_iat_off [i ]=nc ->win_iat_off [i ];
out_iat_slot [i ]=nc ->win_iat_slot [i ];
}
}
else {
res =emit_elf64_binary (&nc ->code ,is_arm ?0xB7 :0x3E ,out_path );
free (nc ->code .data );
}
free (nc ->toks );
free (nc ->rodata .data );
free (nc );
free (src );
return res ;
}
bool native_compile_file(char* src_path, char* out_path, char* arch){
ByteBuf d ;
int64_t a [1 ];
int64_t b [1 ];
int64_t c =0 ;
return native_compile_ex (src_path ,out_path ,arch ,false ,&d ,a ,b ,&c );
}
void a32_insn(ByteBuf* b, int64_t w){
ByteBuf_u32_le (b ,w );
}
void a32_movw(ByteBuf* b, int64_t rd, int64_t imm16){
a32_insn (b ,(int64_t )0xE3000000 |(((imm16 >>12 )&0xF )<<16 )|((rd &15 )<<12 )|(imm16 &0xFFF ));
}
void a32_movt(ByteBuf* b, int64_t rd, int64_t imm16){
a32_insn (b ,(int64_t )0xE3400000 |(((imm16 >>12 )&0xF )<<16 )|((rd &15 )<<12 )|(imm16 &0xFFF ));
}
void a32_imm32(ByteBuf* b, int64_t rd, int64_t imm){
a32_movw (b ,rd ,imm &0xFFFF );
if(((imm >>16 )&0xFFFF )!=0 )a32_movt (b ,rd ,(imm >>16 )&0xFFFF );
}
void a32_mov(ByteBuf* b, int64_t rd, int64_t rm){
a32_insn (b ,(int64_t )0xE1A00000 |((rd &15 )<<12 )|(rm &15 ));
}
void a32_add(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a32_insn (b ,(int64_t )0xE0800000 |((rn &15 )<<16 )|((rd &15 )<<12 )|(rm &15 ));
}
void a32_sub(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a32_insn (b ,(int64_t )0xE0400000 |((rn &15 )<<16 )|((rd &15 )<<12 )|(rm &15 ));
}
void a32_rsb0(ByteBuf* b, int64_t rd, int64_t rn){
a32_insn (b ,(int64_t )0xE2600000 |((rn &15 )<<16 )|((rd &15 )<<12 ));
}
void a32_mul(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a32_insn (b ,(int64_t )0xE0000090 |(2 <<16 )|((rm &15 )<<8 )|(rn &15 ));
if(rd !=2 )a32_mov (b ,rd ,2 );
}
void a32_and(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a32_insn (b ,(int64_t )0xE0000000 |((rn &15 )<<16 )|((rd &15 )<<12 )|(rm &15 ));
}
void a32_orr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a32_insn (b ,(int64_t )0xE1800000 |((rn &15 )<<16 )|((rd &15 )<<12 )|(rm &15 ));
}
void a32_eor(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a32_insn (b ,(int64_t )0xE0200000 |((rn &15 )<<16 )|((rd &15 )<<12 )|(rm &15 ));
}
void a32_lsl(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a32_insn (b ,(int64_t )0xE1A00010 |((rd &15 )<<12 )|((rm &15 )<<8 )|(rn &15 ));
}
void a32_asr(ByteBuf* b, int64_t rd, int64_t rn, int64_t rm){
a32_insn (b ,(int64_t )0xE1A00050 |((rd &15 )<<12 )|((rm &15 )<<8 )|(rn &15 ));
}
void a32_lsl_i(ByteBuf* b, int64_t rd, int64_t rn, int64_t im5){
a32_insn (b ,(int64_t )0xE1A00000 |((rd &15 )<<12 )|((im5 &31 )<<7 )|(rn &15 ));
}
void a32_add_i8(ByteBuf* b, int64_t rd, int64_t rn, int64_t im8){
a32_insn (b ,(int64_t )0xE2800000 |((rn &15 )<<16 )|((rd &15 )<<12 )|(im8 &0xFF ));
}
void a32_sub_i8(ByteBuf* b, int64_t rd, int64_t rn, int64_t im8){
a32_insn (b ,(int64_t )0xE2400000 |((rn &15 )<<16 )|((rd &15 )<<12 )|(im8 &0xFF ));
}
void a32_cmp(ByteBuf* b, int64_t rn, int64_t rm){
a32_insn (b ,(int64_t )0xE1500000 |((rn &15 )<<16 )|(rm &15 ));
}
void a32_cmp_i8(ByteBuf* b, int64_t rn, int64_t im8){
a32_insn (b ,(int64_t )0xE3500000 |((rn &15 )<<16 )|(im8 &0xFF ));
}
void a32_cset(ByteBuf* b, int64_t rd, int64_t cond){
a32_insn (b ,(int64_t )0xE3A00000 |((rd &15 )<<12 ));
a32_insn (b ,(int64_t )(((uint32_t )(cond &15 )<<28 )|0x03A00001 |((uint32_t )(rd &15 )<<12 )));
}
void a32_ldr(ByteBuf* b, int64_t rt, int64_t rn, int64_t off){
a32_insn (b ,(int64_t )0xE5900000 |((rn &15 )<<16 )|((rt &15 )<<12 )|(off &0xFFF ));
}
void a32_str(ByteBuf* b, int64_t rt, int64_t rn, int64_t off){
a32_insn (b ,(int64_t )0xE5800000 |((rn &15 )<<16 )|((rt &15 )<<12 )|(off &0xFFF ));
}
void a32_ldrb(ByteBuf* b, int64_t rt, int64_t rn){
a32_insn (b ,(int64_t )0xE5D00000 |((rn &15 )<<16 )|((rt &15 )<<12 ));
}
void a32_strb(ByteBuf* b, int64_t rt, int64_t rn){
a32_insn (b ,(int64_t )0xE5C00000 |((rn &15 )<<16 )|((rt &15 )<<12 ));
}
void a32_b(ByteBuf* b, int64_t off){
a32_insn (b ,(int64_t )0xEA000000 |(((off -8 )/4 )&0xFFFFFF ));
}
void a32_bl(ByteBuf* b, int64_t off){
a32_insn (b ,(int64_t )0xEB000000 |(((off -8 )/4 )&0xFFFFFF ));
}
void a32_bcc(ByteBuf* b, int64_t cond, int64_t off){
a32_insn (b ,(int64_t )(((uint32_t )(cond &15 )<<28 )|0x0A000000 |((uint32_t )((off -8 )/4 )&0xFFFFFF )));
}
void a32_svc0(ByteBuf* b){
a32_insn (b ,(int64_t )0xEF000000 );
}
void a32_bx_lr(ByteBuf* b){
a32_insn (b ,(int64_t )0xE12FFF1E );
}
bool emit_elf32_arm(ByteBuf* code, char* out_path){
int64_t entry_off =148 ;
int64_t raw_end =entry_off +code ->len ;
int64_t pad =(4 -(raw_end %4 ))%4 ;
int64_t hash_off =raw_end +pad ;
int64_t str_off =hash_off +16 ;
int64_t sym_off =str_off +4 ;
int64_t dyn_off =sym_off +16 ;
int64_t shstr_off =dyn_off +48 ;
int64_t shdr_off =shstr_off +16 ;
int64_t total_sz =shdr_off +160 ;
ByteBuf elf =ByteBuf_new (total_sz +16 );
ByteBuf_u32_le (&elf ,(int64_t )0x464C457F );
ByteBuf_u8 (&elf ,1 );
ByteBuf_u8 (&elf ,1 );
ByteBuf_u8 (&elf ,1 );
ByteBuf_u8 (&elf ,0 );
ByteBuf_u64_le (&elf ,0 );
ByteBuf_u16_le (&elf ,3 );
ByteBuf_u16_le (&elf ,40 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,entry_off );
ByteBuf_u32_le (&elf ,52 );
ByteBuf_u32_le (&elf ,shdr_off );
ByteBuf_u32_le (&elf ,0x05000000 );
ByteBuf_u16_le (&elf ,52 );
ByteBuf_u16_le (&elf ,32 );
ByteBuf_u16_le (&elf ,3 );
ByteBuf_u16_le (&elf ,40 );
ByteBuf_u16_le (&elf ,4 );
ByteBuf_u16_le (&elf ,1 );
ByteBuf_u32_le (&elf ,6 );
ByteBuf_u32_le (&elf ,52 );
ByteBuf_u32_le (&elf ,52 );
ByteBuf_u32_le (&elf ,52 );
ByteBuf_u32_le (&elf ,96 );
ByteBuf_u32_le (&elf ,96 );
ByteBuf_u32_le (&elf ,4 );
ByteBuf_u32_le (&elf ,4 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,total_sz );
ByteBuf_u32_le (&elf ,total_sz );
ByteBuf_u32_le (&elf ,5 );
ByteBuf_u32_le (&elf ,0x1000 );
ByteBuf_u32_le (&elf ,2 );
ByteBuf_u32_le (&elf ,dyn_off );
ByteBuf_u32_le (&elf ,dyn_off );
ByteBuf_u32_le (&elf ,dyn_off );
ByteBuf_u32_le (&elf ,48 );
ByteBuf_u32_le (&elf ,48 );
ByteBuf_u32_le (&elf ,4 );
ByteBuf_u32_le (&elf ,4 );
for(int64_t i =0 ;
i <code ->len ;
i ++)ByteBuf_u8 (&elf ,code ->data [i ]);
for(int64_t i =0 ;
i <pad ;
i ++)ByteBuf_u8 (&elf ,0 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
for(int64_t i =0 ;
i <4 ;
i ++)ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,4 );
ByteBuf_u32_le (&elf ,hash_off );
ByteBuf_u32_le (&elf ,5 );
ByteBuf_u32_le (&elf ,str_off );
ByteBuf_u32_le (&elf ,6 );
ByteBuf_u32_le (&elf ,sym_off );
ByteBuf_u32_le (&elf ,10 );
ByteBuf_u32_le (&elf ,4 );
ByteBuf_u32_le (&elf ,11 );
ByteBuf_u32_le (&elf ,16 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u8 (&elf ,0 );
ByteBuf_u8 (&elf ,46 );
ByteBuf_u8 (&elf ,115 );
ByteBuf_u8 (&elf ,104 );
ByteBuf_u8 (&elf ,115 );
ByteBuf_u8 (&elf ,116 );
ByteBuf_u8 (&elf ,114 );
ByteBuf_u8 (&elf ,116 );
ByteBuf_u8 (&elf ,97 );
ByteBuf_u8 (&elf ,98 );
for(int64_t i =0 ;
i <6 ;
i ++)ByteBuf_u8 (&elf ,0 );
for(int64_t i =0 ;
i <10 ;
i ++)ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,3 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,shstr_off );
ByteBuf_u32_le (&elf ,16 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,3 );
ByteBuf_u32_le (&elf ,2 );
ByteBuf_u32_le (&elf ,str_off );
ByteBuf_u32_le (&elf ,str_off );
ByteBuf_u32_le (&elf ,4 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,1 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,6 );
ByteBuf_u32_le (&elf ,2 );
ByteBuf_u32_le (&elf ,dyn_off );
ByteBuf_u32_le (&elf ,dyn_off );
ByteBuf_u32_le (&elf ,48 );
ByteBuf_u32_le (&elf ,2 );
ByteBuf_u32_le (&elf ,0 );
ByteBuf_u32_le (&elf ,4 );
ByteBuf_u32_le (&elf ,8 );
bool ok_w =ByteBuf_write_exec (&elf ,out_path );
free (elf .data );
return ok_w ;
}
int64_t a32_emit_sdiv(NatComp* nc){
int64_t off =nc ->code .len ;
a32_insn (&nc ->code ,(int64_t )0xE92D4070 );
a32_cmp_i8 (&nc ->code ,1 ,0 );
int64_t dz =nc ->code .len ;
a32_bcc (&nc ->code ,0 ,0 );
a32_eor (&nc ->code ,4 ,0 ,1 );
a32_mov (&nc ->code ,5 ,0 );
a32_cmp_i8 (&nc ->code ,0 ,0 );
int64_t p0 =nc ->code .len ;
a32_bcc (&nc ->code ,10 ,0 );
a32_rsb0 (&nc ->code ,0 ,0 );
ByteBuf_patch_u32_le (&nc ->code ,p0 ,(int64_t )0xAA000000 |(((nc ->code .len -p0 -8 )/4 )&0xFFFFFF ));
a32_cmp_i8 (&nc ->code ,1 ,0 );
int64_t p1 =nc ->code .len ;
a32_bcc (&nc ->code ,10 ,0 );
a32_rsb0 (&nc ->code ,1 ,1 );
ByteBuf_patch_u32_le (&nc ->code ,p1 ,(int64_t )0xAA000000 |(((nc ->code .len -p1 -8 )/4 )&0xFFFFFF ));
a32_movw (&nc ->code ,2 ,0 );
a32_movw (&nc ->code ,3 ,0 );
a32_movw (&nc ->code ,6 ,32 );
int64_t lp =nc ->code .len ;
a32_lsl_i (&nc ->code ,3 ,3 ,1 );
a32_insn (&nc ->code ,(int64_t )0xE1833FA0 );
a32_lsl_i (&nc ->code ,0 ,0 ,1 );
a32_lsl_i (&nc ->code ,2 ,2 ,1 );
a32_cmp (&nc ->code ,3 ,1 );
int64_t sk =nc ->code .len ;
a32_bcc (&nc ->code ,3 ,0 );
a32_sub (&nc ->code ,3 ,3 ,1 );
a32_add_i8 (&nc ->code ,2 ,2 ,1 );
ByteBuf_patch_u32_le (&nc ->code ,sk ,(int64_t )0x3A000000 |(((nc ->code .len -sk -8 )/4 )&0xFFFFFF ));
a32_sub_i8 (&nc ->code ,6 ,6 ,1 );
a32_cmp_i8 (&nc ->code ,6 ,0 );
a32_bcc (&nc ->code ,1 ,lp -nc ->code .len );
a32_mov (&nc ->code ,0 ,2 );
a32_mov (&nc ->code ,1 ,3 );
a32_cmp_i8 (&nc ->code ,4 ,0 );
int64_t sq =nc ->code .len ;
a32_bcc (&nc ->code ,10 ,0 );
a32_rsb0 (&nc ->code ,0 ,0 );
ByteBuf_patch_u32_le (&nc ->code ,sq ,(int64_t )0xAA000000 |(((nc ->code .len -sq -8 )/4 )&0xFFFFFF ));
a32_cmp_i8 (&nc ->code ,5 ,0 );
int64_t sr =nc ->code .len ;
a32_bcc (&nc ->code ,10 ,0 );
a32_rsb0 (&nc ->code ,1 ,1 );
ByteBuf_patch_u32_le (&nc ->code ,sr ,(int64_t )0xAA000000 |(((nc ->code .len -sr -8 )/4 )&0xFFFFFF ));
a32_insn (&nc ->code ,(int64_t )0xE8BD8070 );
ByteBuf_patch_u32_le (&nc ->code ,dz ,(int64_t )0x0A000000 |(((nc ->code .len -dz -8 )/4 )&0xFFFFFF ));
a32_movw (&nc ->code ,0 ,0 );
a32_movw (&nc ->code ,1 ,0 );
a32_insn (&nc ->code ,(int64_t )0xE8BD8070 );
return off ;
}
void a32_load_loc(NatComp* nc, int64_t rt, int64_t idx){
if(idx <3 )a32_mov (&nc ->code ,rt ,4 +idx );
else a32_ldr (&nc ->code ,rt ,11 ,(idx -3 )*4 );
}
void a32_store_loc(NatComp* nc, int64_t idx, int64_t rs){
if(idx <3 )a32_mov (&nc ->code ,4 +idx ,rs );
else a32_str (&nc ->code ,rs ,11 ,(idx -3 )*4 );
}
void a32_push0(NatComp* nc){
a32_insn (&nc ->code ,(int64_t )0xE92D0001 );
}
void a32_pop(NatComp* nc, int64_t rt){
a32_insn (&nc ->code ,(int64_t )0xE49D0004 |((rt &15 )<<12 ));
}
void a32_patchj(NatComp* nc, int64_t poff, int64_t toff){
uint32_t orig =(uint32_t )ByteBuf_get_u32_le (&nc ->code ,poff );
ByteBuf_patch_u32_le (&nc ->code ,poff ,(int64_t )((orig &(uint32_t )0xFF000000 )|((uint32_t )((toff -poff -8 )/4 )&(uint32_t )0xFFFFFF )));
}
void a32_emit_str_ptr(NatComp* nc, char* s, int64_t reg){
int64_t sl =(int64_t )strlen (s );
int64_t ro =nc ->rodata .len ;
for(int64_t k =0 ;
k <sl ;
k ++)ByteBuf_u8 (&nc ->rodata ,(int64_t )s [k ]);
ByteBuf_u8 (&nc ->rodata ,0 );
nc ->str_patch_off [nc ->str_cnt ]=nc ->code .len ;
nc ->str_ro_off [nc ->str_cnt ]=ro ;
nc ->str_patch_end [nc ->str_cnt ++]=reg ;
a32_movw (&nc ->code ,reg ,0 );
a32_movt (&nc ->code ,reg ,0 );
a32_add (&nc ->code ,reg ,15 ,reg );
}
NatVal a32_parse_expr(NatComp* nc, int64_t sdiv_off);
int64_t a32_call_args(NatComp* nc, int64_t sdiv_off){
int64_t argc =0 ;
while(!nc_is (nc ,")")&&nc ->pos <nc ->cnt ){
int64_t op =nc ->pos ;
NatVal av =a32_parse_expr (nc ,sdiv_off );
if(av .is_const )a32_imm32 (&nc ->code ,0 ,av .cval );
a32_push0 (nc );
argc ++;
nc_eat (nc ,",");
if(nc ->pos ==op )break ;
}
nc_eat (nc ,")");
if(argc <=4 ){
for(int64_t a =argc -1 ;
a >=0 ;
a --)a32_pop (nc ,a );
}
else {
for(int64_t a =0 ;
a <4 ;
a ++)a32_ldr (&nc ->code ,a ,13 ,(argc -1 -a )*4 );
for(int64_t a =4 ;
a <argc ;
a ++){
a32_ldr (&nc ->code ,12 ,13 ,(argc -1 -a )*4 );
a32_str (&nc ->code ,12 ,13 ,a *4 );
}
a32_add_i8 (&nc ->code ,13 ,13 ,16 );
}
return argc ;
}
NatVal a32_parse_primary(NatComp* nc, int64_t sdiv_off){
NatTok t =nc ->toks [nc ->pos ];
if(t .kind ==2 ){
nc ->pos ++;
NatVal v ={
1 ,t .ival }
;
return v ;
}
if(t .kind ==3 ){
nc ->pos ++;
a32_emit_str_ptr (nc ,t .text ,0 );
NatVal v ={
0 ,0 }
;
return v ;
}
if(nc_eat (nc ,"(")){
NatVal v =a32_parse_expr (nc ,sdiv_off );
nc_eat (nc ,")");
return v ;
}
if(t .kind ==1 ){
nc ->pos ++;
if(strcmp (t .text ,"arena_alloc")==0 &&nc_eat (nc ,"(")){
NatVal sz =a32_parse_expr (nc ,sdiv_off );
nc_eat (nc ,")");
if(sz .is_const )a32_imm32 (&nc ->code ,1 ,(sz .cval +7 )&~(int64_t )7 );
else {
a32_add_i8 (&nc ->code ,0 ,0 ,7 );
a32_imm32 (&nc ->code ,1 ,~(int64_t )7 );
a32_and (&nc ->code ,1 ,0 ,1 );
}
a32_mov (&nc ->code ,0 ,9 );
a32_add (&nc ->code ,2 ,9 ,1 );
a32_cmp (&nc ->code ,2 ,10 );
a32_bcc (&nc ->code ,8 ,8 );
a32_mov (&nc ->code ,9 ,2 );
NatVal v ={
0 ,0 }
;
return v ;
}
if(strcmp (t .text ,"sys_argc")==0 &&nc_eat (nc ,"(")){
nc_eat (nc ,")");
a32_ldr (&nc ->code ,0 ,8 ,0 );
NatVal v ={
0 ,0 }
;
return v ;
}
if(strcmp (t .text ,"sys_argv")==0 &&nc_eat (nc ,"(")){
a32_call_args (nc ,sdiv_off );
a32_add_i8 (&nc ->code ,0 ,0 ,1 );
a32_lsl_i (&nc ->code ,0 ,0 ,2 );
a32_add (&nc ->code ,0 ,8 ,0 );
a32_ldr (&nc ->code ,0 ,0 ,0 );
NatVal v ={
0 ,0 }
;
return v ;
}
if(strcmp (t .text ,"sys_time_ms")==0 &&nc_eat (nc ,"(")){
nc_eat (nc ,")");
a32_sub_i8 (&nc ->code ,13 ,13 ,8 );
a32_movw (&nc ->code ,0 ,1 );
a32_mov (&nc ->code ,1 ,13 );
a32_movw (&nc ->code ,7 ,263 );
a32_svc0 (&nc ->code );
a32_ldr (&nc ->code ,0 ,13 ,0 );
a32_imm32 (&nc ->code ,2 ,1000 );
a32_mul (&nc ->code ,0 ,0 ,2 );
a32_add_i8 (&nc ->code ,13 ,13 ,8 );
NatVal v ={
0 ,0 }
;
return v ;
}
if(strcmp (t .text ,"sys_mmap")==0 &&nc_eat (nc ,"(")){
a32_call_args (nc ,sdiv_off );
a32_mov (&nc ->code ,1 ,0 );
a32_movw (&nc ->code ,0 ,0 );
a32_movw (&nc ->code ,2 ,3 );
a32_movw (&nc ->code ,3 ,0x22 );
a32_imm32 (&nc ->code ,12 ,-1 );
a32_mov (&nc ->code ,4 ,12 );
a32_movw (&nc ->code ,5 ,0 );
a32_movw (&nc ->code ,7 ,192 );
a32_svc0 (&nc ->code );
NatVal v ={
0 ,0 }
;
return v ;
}
if(strcmp (t .text ,"sys_mprotect_rx")==0 &&nc_eat (nc ,"(")){
a32_call_args (nc ,sdiv_off );
a32_push0 (nc );
a32_mov (&nc ->code ,12 ,1 );
a32_movw (&nc ->code ,2 ,5 );
a32_movw (&nc ->code ,7 ,125 );
a32_svc0 (&nc ->code );
a32_pop (nc ,0 );
a32_add (&nc ->code ,1 ,0 ,12 );
a32_movw (&nc ->code ,2 ,0 );
a32_movw (&nc ->code ,7 ,2 );
a32_movt (&nc ->code ,7 ,15 );
a32_svc0 (&nc ->code );
NatVal v ={
0 ,0 }
;
return v ;
}
if(strcmp (t .text ,"sys_call1")==0 &&nc_eat (nc ,"(")){
a32_call_args (nc ,sdiv_off );
a32_mov (&nc ->code ,12 ,0 );
a32_mov (&nc ->code ,0 ,1 );
a32_insn (&nc ->code ,(int64_t )0xE12FFF3C );
NatVal v ={
0 ,0 }
;
return v ;
}
if((strcmp (t .text ,"sys_open")==0 ||strcmp (t .text ,"sys_read")==0 ||strcmp (t .text ,"sys_write")==0 ||strcmp (t .text ,"sys_close")==0 ||strcmp (t .text ,"sys_chmod")==0 ||strcmp (t .text ,"sys_unlink")==0 )&&nc_eat (nc ,"(")){
a32_call_args (nc ,sdiv_off );
if(strcmp (t .text ,"sys_chmod")==0 ){
a32_movw (&nc ->code ,3 ,0 );
a32_mov (&nc ->code ,2 ,1 );
a32_mov (&nc ->code ,1 ,0 );
a32_imm32 (&nc ->code ,0 ,-100 );
a32_movw (&nc ->code ,7 ,333 );
a32_svc0 (&nc ->code );
}
else if(strcmp (t .text ,"sys_unlink")==0 ){
a32_movw (&nc ->code ,2 ,0 );
a32_mov (&nc ->code ,1 ,0 );
a32_imm32 (&nc ->code ,0 ,-100 );
a32_movw (&nc ->code ,7 ,328 );
a32_svc0 (&nc ->code );
}
else {
int64_t nr =6 ;
if(strcmp (t .text ,"sys_open")==0 )nr =5 ;
else if(strcmp (t .text ,"sys_write")==0 )nr =4 ;
else if(strcmp (t .text ,"sys_read")==0 )nr =3 ;
a32_movw (&nc ->code ,7 ,nr );
a32_svc0 (&nc ->code );
}
NatVal v ={
0 ,0 }
;
return v ;
}
if((strcmp (t .text ,"mem_get64")==0 ||strcmp (t .text ,"mem_get8")==0 ||strcmp (t .text ,"mem_put64")==0 ||strcmp (t .text ,"mem_put8")==0 )&&nc_eat (nc ,"(")){
a32_call_args (nc ,sdiv_off );
if(strcmp (t .text ,"mem_get64")==0 ){
a32_lsl_i (&nc ->code ,1 ,1 ,2 );
a32_add (&nc ->code ,0 ,0 ,1 );
a32_ldr (&nc ->code ,0 ,0 ,0 );
}
else if(strcmp (t .text ,"mem_get8")==0 ){
a32_add (&nc ->code ,0 ,0 ,1 );
a32_ldrb (&nc ->code ,0 ,0 );
}
else if(strcmp (t .text ,"mem_put64")==0 ){
a32_lsl_i (&nc ->code ,1 ,1 ,2 );
a32_add (&nc ->code ,0 ,0 ,1 );
a32_str (&nc ->code ,2 ,0 ,0 );
}
else {
a32_add (&nc ->code ,0 ,0 ,1 );
a32_strb (&nc ->code ,2 ,0 );
}
NatVal v ={
0 ,0 }
;
return v ;
}
if(nc_eat (nc ,"(")){
int64_t ac =a32_call_args (nc ,sdiv_off );
strncpy (nc ->call_target_fn [nc ->call_cnt ],t .text ,63 );
nc ->call_patch_off [nc ->call_cnt ++]=nc ->code .len ;
a32_bl (&nc ->code ,0 );
if(ac >4 )a32_add_i8 (&nc ->code ,13 ,13 ,(ac -4 )*4 );
NatVal v ={
0 ,0 }
;
return v ;
}
int64_t idx =nc_find_loc (nc ,t .text );
if(idx >=0 )a32_load_loc (nc ,0 ,idx );
if(nc_eat (nc ,"[")){
a32_push0 (nc );
NatVal iv =a32_parse_expr (nc ,sdiv_off );
if(iv .is_const )a32_imm32 (&nc ->code ,0 ,iv .cval );
nc_eat (nc ,"]");
a32_lsl_i (&nc ->code ,1 ,0 ,2 );
a32_pop (nc ,0 );
a32_add (&nc ->code ,0 ,0 ,1 );
a32_ldr (&nc ->code ,0 ,0 ,0 );
}
NatVal v ={
0 ,0 }
;
return v ;
}
NatVal z ={
1 ,0 }
;
return z ;
}
NatVal a32_parse_unary(NatComp* nc, int64_t sd){
if(nc_eat (nc ,"-")){
NatVal v =a32_parse_unary (nc ,sd );
if(v .is_const ){
v .cval =-v .cval ;
return v ;
}
a32_rsb0 (&nc ->code ,0 ,0 );
return v ;
}
if(nc_eat (nc ,"!")){
NatVal v =a32_parse_unary (nc ,sd );
if(v .is_const ){
v .cval =v .cval ==0 ?1 :0 ;
return v ;
}
a32_cmp_i8 (&nc ->code ,0 ,0 );
a32_cset (&nc ->code ,0 ,0 );
return v ;
}
return a32_parse_primary (nc ,sd );
}
NatVal a32_binop(NatComp* nc, char* op, NatVal l, NatVal r, bool pushed, int64_t sd){
if(l .is_const &&r .is_const ){
int64_t a =l .cval ;
int64_t b =r .cval ;
int64_t res =0 ;
if(strcmp (op ,"+")==0 )res =a +b ;
else if(strcmp (op ,"-")==0 )res =a -b ;
else if(strcmp (op ,"*")==0 )res =a *b ;
else if(strcmp (op ,"/")==0 )res =b ?a /b :0 ;
else if(strcmp (op ,"%")==0 )res =b ?a %b :0 ;
else if(strcmp (op ,"&")==0 )res =a &b ;
else if(strcmp (op ,"|")==0 )res =a |b ;
else if(strcmp (op ,"^")==0 )res =a ^b ;
else if(strcmp (op ,"<<")==0 )res =a <<b ;
else if(strcmp (op ,">>")==0 )res =a >>b ;
else if(strcmp (op ,"==")==0 )res =a ==b ;
else if(strcmp (op ,"!=")==0 )res =a !=b ;
else if(strcmp (op ,"<")==0 )res =a <b ;
else if(strcmp (op ,"<=")==0 )res =a <=b ;
else if(strcmp (op ,">")==0 )res =a >b ;
else if(strcmp (op ,">=")==0 )res =a >=b ;
NatVal o ={
1 ,res }
;
return o ;
}
if(r .is_const ){
if(pushed )a32_pop (nc ,0 );
a32_imm32 (&nc ->code ,1 ,r .cval );
}
else if(l .is_const ){
a32_mov (&nc ->code ,1 ,0 );
a32_imm32 (&nc ->code ,0 ,l .cval );
}
else {
a32_mov (&nc ->code ,1 ,0 );
a32_pop (nc ,0 );
}
if(strcmp (op ,"+")==0 )a32_add (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"-")==0 )a32_sub (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"*")==0 )a32_mul (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"/")==0 )a32_bl (&nc ->code ,sd -nc ->code .len );
else if(strcmp (op ,"%")==0 ){
a32_bl (&nc ->code ,sd -nc ->code .len );
a32_mov (&nc ->code ,0 ,1 );
}
else if(strcmp (op ,"&")==0 )a32_and (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"|")==0 )a32_orr (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"^")==0 )a32_eor (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,"<<")==0 )a32_lsl (&nc ->code ,0 ,0 ,1 );
else if(strcmp (op ,">>")==0 )a32_asr (&nc ->code ,0 ,0 ,1 );
else {
a32_cmp (&nc ->code ,0 ,1 );
int64_t cc =0 ;
if(strcmp (op ,"!=")==0 )cc =1 ;
else if(strcmp (op ,"<")==0 )cc =11 ;
else if(strcmp (op ,"<=")==0 )cc =13 ;
else if(strcmp (op ,">")==0 )cc =12 ;
else if(strcmp (op ,">=")==0 )cc =10 ;
a32_cset (&nc ->code ,0 ,cc );
}
NatVal rt ={
0 ,0 }
;
return rt ;
}
NatVal a32_parse_mul(NatComp* nc, int64_t sd){
NatVal l =a32_parse_unary (nc ,sd );
while(nc_is (nc ,"*")||nc_is (nc ,"/")||nc_is (nc ,"%")){
char op [4 ];
strcpy (op ,nc ->toks [nc ->pos ++].text );
bool p =false ;
if(!l .is_const &&!nc_is_lit_leaf (nc )){
a32_push0 (nc );
p =true ;
}
l =a32_binop (nc ,op ,l ,a32_parse_unary (nc ,sd ),p ,sd );
}
return l ;
}
NatVal a32_parse_add(NatComp* nc, int64_t sd){
NatVal l =a32_parse_mul (nc ,sd );
while(nc_is (nc ,"+")||nc_is (nc ,"-")){
char op [4 ];
strcpy (op ,nc ->toks [nc ->pos ++].text );
bool p =false ;
if(!l .is_const &&!nc_is_lit_leaf (nc )){
a32_push0 (nc );
p =true ;
}
l =a32_binop (nc ,op ,l ,a32_parse_mul (nc ,sd ),p ,sd );
}
return l ;
}
NatVal a32_bit(NatComp* nc, int64_t sd){
NatVal l =a32_parse_add (nc ,sd );
while(nc_is (nc ,"&")||nc_is (nc ,"|")||nc_is (nc ,"^")||nc_is (nc ,"<<")||nc_is (nc ,">>")){
char op [4 ];
strcpy (op ,nc ->toks [nc ->pos ++].text );
bool p =false ;
if(!l .is_const &&!nc_is_lit_leaf (nc )){
a32_push0 (nc );
p =true ;
}
l =a32_binop (nc ,op ,l ,a32_parse_add (nc ,sd ),p ,sd );
}
return l ;
}
NatVal a32_cmp_e(NatComp* nc, int64_t sd){
NatVal l =a32_bit (nc ,sd );
while(nc_is (nc ,"==")||nc_is (nc ,"!=")||nc_is (nc ,"<")||nc_is (nc ,"<=")||nc_is (nc ,">")||nc_is (nc ,">=")){
char op [4 ];
strcpy (op ,nc ->toks [nc ->pos ++].text );
bool p =false ;
if(!l .is_const &&!nc_is_lit_leaf (nc )){
a32_push0 (nc );
p =true ;
}
l =a32_binop (nc ,op ,l ,a32_bit (nc ,sd ),p ,sd );
}
return l ;
}
NatVal a32_and_e(NatComp* nc, int64_t sd){
NatVal l =a32_cmp_e (nc ,sd );
while(nc_eat (nc ,"&&")){
if(l .is_const )a32_imm32 (&nc ->code ,0 ,l .cval );
a32_cmp_i8 (&nc ->code ,0 ,0 );
int64_t jf =nc ->code .len ;
a32_bcc (&nc ->code ,0 ,0 );
NatVal r =a32_cmp_e (nc ,sd );
if(r .is_const )a32_imm32 (&nc ->code ,0 ,r .cval );
a32_cmp_i8 (&nc ->code ,0 ,0 );
a32_cset (&nc ->code ,0 ,1 );
int64_t je =nc ->code .len ;
a32_b (&nc ->code ,0 );
a32_patchj (nc ,jf ,nc ->code .len );
a32_movw (&nc ->code ,0 ,0 );
a32_patchj (nc ,je ,nc ->code .len );
l .is_const =0 ;
}
return l ;
}
NatVal a32_parse_expr(NatComp* nc, int64_t sd){
NatVal l =a32_and_e (nc ,sd );
while(nc_eat (nc ,"||")){
if(l .is_const )a32_imm32 (&nc ->code ,0 ,l .cval );
a32_cmp_i8 (&nc ->code ,0 ,0 );
int64_t jt =nc ->code .len ;
a32_bcc (&nc ->code ,1 ,0 );
NatVal r =a32_and_e (nc ,sd );
if(r .is_const )a32_imm32 (&nc ->code ,0 ,r .cval );
a32_cmp_i8 (&nc ->code ,0 ,0 );
a32_cset (&nc ->code ,0 ,1 );
int64_t je =nc ->code .len ;
a32_b (&nc ->code ,0 );
a32_patchj (nc ,jt ,nc ->code .len );
a32_movw (&nc ->code ,0 ,1 );
a32_patchj (nc ,je ,nc ->code .len );
l .is_const =0 ;
}
return l ;
}
void a32_parse_block(NatComp* nc, int64_t sd);
void a32_parse_stmt(NatComp* nc, int64_t sd);
void a32_emit_defers(NatComp* nc, int64_t sd){
if(nc ->defer_cnt ==0 )return ;
int64_t sv =nc ->pos ;
for(int64_t d =nc ->defer_cnt -1 ;
d >=0 ;
d --){
nc ->pos =nc ->defer_pos [d ];
a32_parse_stmt (nc ,sd );
}
nc ->pos =sv ;
}
void a32_parse_stmt(NatComp* nc, int64_t sd){
if(nc_eat (nc ,";"))return ;
if(nc_is (nc ,"\x7b")){
a32_parse_block (nc ,sd );
return ;
}
if(nc_eat (nc ,"defer")){
nc ->defer_pos [nc ->defer_cnt ++]=nc ->pos ;
while(nc ->pos <nc ->cnt &&!nc_eat (nc ,";"))nc ->pos ++;
return ;
}
if(nc_eat (nc ,"say_str")){
nc_eat (nc ,"(");
NatVal v =a32_parse_expr (nc ,sd );
if(v .is_const )a32_imm32 (&nc ->code ,0 ,v .cval );
nc_eat (nc ,")");
nc_eat (nc ,";");
a32_bl (&nc ->code ,nc ->print_str_off -nc ->code .len );
return ;
}
if(nc_eat (nc ,"say")){
if(nc ->toks [nc ->pos ].kind ==3 ){
char *s =nc ->toks [nc ->pos ++].text ;
int64_t sl =(int64_t )strlen (s );
int64_t ro =nc ->rodata .len ;
for(int64_t k =0 ;
k <sl ;
k ++)ByteBuf_u8 (&nc ->rodata ,(int64_t )s [k ]);
ByteBuf_u8 (&nc ->rodata ,10 );
a32_movw (&nc ->code ,0 ,1 );
nc ->str_patch_off [nc ->str_cnt ]=nc ->code .len ;
nc ->str_ro_off [nc ->str_cnt ]=ro ;
nc ->str_patch_end [nc ->str_cnt ++]=1 ;
a32_movw (&nc ->code ,1 ,0 );
a32_movt (&nc ->code ,1 ,0 );
a32_add (&nc ->code ,1 ,15 ,1 );
a32_imm32 (&nc ->code ,2 ,sl +1 );
a32_movw (&nc ->code ,7 ,4 );
a32_svc0 (&nc ->code );
}
else {
int64_t vi =(nc ->toks [nc ->pos ].kind ==1 )?nc_find_loc (nc ,nc ->toks [nc ->pos ].text ):-1 ;
bool is_s =(vi >=0 &&nc ->loc_is_str [vi ]!=0 );
NatVal v =a32_parse_expr (nc ,sd );
if(v .is_const )a32_imm32 (&nc ->code ,0 ,v .cval );
a32_bl (&nc ->code ,(is_s ?nc ->print_str_off :nc ->print_i64_off )-nc ->code .len );
}
nc_eat (nc ,";");
return ;
}
if(nc_eat (nc ,"let")||nc_eat (nc ,"mut")){
nc_eat (nc ,"mut");
char vn [64 ];
strncpy (vn ,nc ->toks [nc ->pos ++].text ,63 );
if(nc_eat (nc ,":"))nc ->pos ++;
nc_eat (nc ,"=");
bool is_s =(nc ->toks [nc ->pos ].kind ==3 );
NatVal v =a32_parse_expr (nc ,sd );
if(v .is_const )a32_imm32 (&nc ->code ,0 ,v .cval );
int64_t idx =nc_add_loc (nc ,vn );
nc ->loc_is_str [idx ]=is_s ?1 :0 ;
a32_store_loc (nc ,idx ,0 );
nc_eat (nc ,";");
return ;
}
if(nc_eat (nc ,"return")){
if(!nc_is (nc ,";")&&!nc_is (nc ,"\x7d")){
NatVal v =a32_parse_expr (nc ,sd );
if(v .is_const )a32_imm32 (&nc ->code ,0 ,v .cval );
}
a32_push0 (nc );
a32_emit_defers (nc ,sd );
a32_pop (nc ,0 );
nc ->ret_patches [nc ->ret_cnt ++]=nc ->code .len ;
a32_b (&nc ->code ,0 );
nc_eat (nc ,";");
return ;
}
if(nc_eat (nc ,"if")){
NatVal c =a32_parse_expr (nc ,sd );
if(c .is_const )a32_imm32 (&nc ->code ,0 ,c .cval );
a32_cmp_i8 (&nc ->code ,0 ,0 );
int64_t fj =nc ->code .len ;
a32_bcc (&nc ->code ,0 ,0 );
a32_parse_block (nc ,sd );
if(nc_eat (nc ,"else")){
int64_t ej =nc ->code .len ;
a32_b (&nc ->code ,0 );
a32_patchj (nc ,fj ,nc ->code .len );
a32_parse_stmt (nc ,sd );
a32_patchj (nc ,ej ,nc ->code .len );
}
else a32_patchj (nc ,fj ,nc ->code .len );
return ;
}
if(nc_eat (nc ,"while")){
int64_t lt =nc ->code .len ;
NatVal c =a32_parse_expr (nc ,sd );
if(c .is_const )a32_imm32 (&nc ->code ,0 ,c .cval );
a32_cmp_i8 (&nc ->code ,0 ,0 );
int64_t ej =nc ->code .len ;
a32_bcc (&nc ->code ,0 ,0 );
a32_parse_block (nc ,sd );
a32_b (&nc ->code ,lt -nc ->code .len );
a32_patchj (nc ,ej ,nc ->code .len );
return ;
}
if(nc_eat (nc ,"for")){
char iv [64 ];
strncpy (iv ,nc ->toks [nc ->pos ++].text ,63 );
nc_eat (nc ,"in");
NatVal sv =a32_parse_expr (nc ,sd );
if(sv .is_const )a32_imm32 (&nc ->code ,0 ,sv .cval );
int64_t ii =nc_add_loc (nc ,iv );
a32_store_loc (nc ,ii ,0 );
nc_eat (nc ,"..");
NatVal ev =a32_parse_expr (nc ,sd );
if(ev .is_const )a32_imm32 (&nc ->code ,0 ,ev .cval );
char en [64 ];
snprintf (en ,64 ,"__e_%lld",(long long )nc ->loc_cnt );
int64_t ei =nc_add_loc (nc ,en );
a32_store_loc (nc ,ei ,0 );
int64_t lt =nc ->code .len ;
a32_load_loc (nc ,0 ,ii );
a32_load_loc (nc ,1 ,ei );
a32_cmp (&nc ->code ,0 ,1 );
int64_t ej =nc ->code .len ;
a32_bcc (&nc ->code ,10 ,0 );
a32_parse_block (nc ,sd );
a32_load_loc (nc ,0 ,ii );
a32_add_i8 (&nc ->code ,0 ,0 ,1 );
a32_store_loc (nc ,ii ,0 );
a32_b (&nc ->code ,lt -nc ->code .len );
a32_patchj (nc ,ej ,nc ->code .len );
return ;
}
if(nc ->toks [nc ->pos ].kind ==1 &&strcmp (nc ->toks [nc ->pos +1 ].text ,"[")==0 ){
char an [64 ];
strncpy (an ,nc ->toks [nc ->pos ].text ,63 );
nc ->pos +=2 ;
NatVal iv =a32_parse_expr (nc ,sd );
if(iv .is_const )a32_imm32 (&nc ->code ,0 ,iv .cval );
a32_push0 (nc );
nc_eat (nc ,"]");
nc_eat (nc ,"=");
NatVal val =a32_parse_expr (nc ,sd );
if(val .is_const )a32_imm32 (&nc ->code ,0 ,val .cval );
int64_t ai =nc_find_loc (nc ,an );
a32_pop (nc ,1 );
a32_lsl_i (&nc ->code ,1 ,1 ,2 );
a32_load_loc (nc ,2 ,ai );
a32_add (&nc ->code ,1 ,2 ,1 );
a32_str (&nc ->code ,0 ,1 ,0 );
nc_eat (nc ,";");
return ;
}
if(nc ->toks [nc ->pos ].kind ==1 &&strcmp (nc ->toks [nc ->pos +1 ].text ,"=")==0 ){
char vn [64 ];
strncpy (vn ,nc ->toks [nc ->pos ].text ,63 );
nc ->pos +=2 ;
NatVal v =a32_parse_expr (nc ,sd );
if(v .is_const )a32_imm32 (&nc ->code ,0 ,v .cval );
int64_t idx =nc_find_loc (nc ,vn );
if(idx >=0 )a32_store_loc (nc ,idx ,0 );
nc_eat (nc ,";");
return ;
}
a32_parse_expr (nc ,sd );
nc_eat (nc ,";");
}
void a32_parse_block(NatComp* nc, int64_t sd){
nc_eat (nc ,"\x7b");
while(!nc_is (nc ,"\x7d")&&nc ->pos <nc ->cnt ){
int64_t op =nc ->pos ;
a32_parse_stmt (nc ,sd );
if(nc ->pos ==op )nc ->pos ++;
}
nc_eat (nc ,"\x7d");
}
bool native_compile_arm32(char* src_path, char* out_path){
FILE *f =fopen (src_path ,"rb");
if(!f )return false ;
fseek (f ,0 ,SEEK_END );
long sz =ftell (f );
fseek (f ,0 ,SEEK_SET );
char *src =(char *)malloc ((size_t )sz +1 );
fread (src ,1 ,(size_t )sz ,f );
src [sz ]='\0' ;
fclose (f );
NatComp *nc =(NatComp *)calloc (1 ,sizeof (NatComp ));
nc ->toks =(NatTok *)calloc (65536 ,sizeof (NatTok ));
nc ->cnt =nat_tokenize (src ,nc ->toks );
nc ->code =ByteBuf_new (65536 );
nc ->rodata =ByteBuf_new (16384 );
a32_mov (&nc ->code ,8 ,13 );
a32_movw (&nc ->code ,0 ,0 );
a32_movw (&nc ->code ,1 ,0 );
a32_movt (&nc ->code ,1 ,0x200 );
a32_movw (&nc ->code ,2 ,3 );
a32_movw (&nc ->code ,3 ,0x22 );
a32_imm32 (&nc ->code ,12 ,-1 );
a32_mov (&nc ->code ,4 ,12 );
a32_movw (&nc ->code ,5 ,0 );
a32_movw (&nc ->code ,7 ,192 );
a32_svc0 (&nc ->code );
a32_mov (&nc ->code ,9 ,0 );
a32_movw (&nc ->code ,1 ,0 );
a32_movt (&nc ->code ,1 ,0x200 );
a32_add (&nc ->code ,10 ,0 ,1 );
nc ->call_patch_off [0 ]=nc ->code .len ;
strcpy (nc ->call_target_fn [0 ],"main");
nc ->call_cnt =1 ;
a32_bl (&nc ->code ,0 );
a32_movw (&nc ->code ,7 ,1 );
a32_svc0 (&nc ->code );
int64_t sd =a32_emit_sdiv (nc );
nc ->print_i64_off =nc ->code .len ;
a32_insn (&nc ->code ,(int64_t )0xE92D4070 );
a32_sub_i8 (&nc ->code ,13 ,13 ,32 );
a32_add_i8 (&nc ->code ,4 ,13 ,31 );
a32_movw (&nc ->code ,2 ,10 );
a32_strb (&nc ->code ,2 ,4 );
a32_movw (&nc ->code ,5 ,0 );
a32_cmp_i8 (&nc ->code ,0 ,0 );
int64_t sn =nc ->code .len ;
a32_bcc (&nc ->code ,10 ,0 );
a32_movw (&nc ->code ,5 ,1 );
a32_rsb0 (&nc ->code ,0 ,0 );
ByteBuf_patch_u32_le (&nc ->code ,sn ,(int64_t )0xAA000000 |(((nc ->code .len -sn -8 )/4 )&0xFFFFFF ));
a32_movw (&nc ->code ,6 ,10 );
int64_t lt =nc ->code .len ;
a32_sub_i8 (&nc ->code ,4 ,4 ,1 );
a32_mov (&nc ->code ,1 ,6 );
a32_bl (&nc ->code ,sd -nc ->code .len );
a32_add_i8 (&nc ->code ,1 ,1 ,48 );
a32_strb (&nc ->code ,1 ,4 );
a32_cmp_i8 (&nc ->code ,0 ,0 );
a32_bcc (&nc ->code ,1 ,lt -nc ->code .len );
a32_cmp_i8 (&nc ->code ,5 ,0 );
int64_t sm =nc ->code .len ;
a32_bcc (&nc ->code ,0 ,0 );
a32_sub_i8 (&nc ->code ,4 ,4 ,1 );
a32_movw (&nc ->code ,2 ,45 );
a32_strb (&nc ->code ,2 ,4 );
ByteBuf_patch_u32_le (&nc ->code ,sm ,(int64_t )0x0A000000 |(((nc ->code .len -sm -8 )/4 )&0xFFFFFF ));
a32_add_i8 (&nc ->code ,2 ,13 ,32 );
a32_sub (&nc ->code ,2 ,2 ,4 );
a32_mov (&nc ->code ,1 ,4 );
a32_movw (&nc ->code ,0 ,1 );
a32_movw (&nc ->code ,7 ,4 );
a32_svc0 (&nc ->code );
a32_add_i8 (&nc ->code ,13 ,13 ,32 );
a32_insn (&nc ->code ,(int64_t )0xE8BD8070 );
nc ->print_str_off =nc ->code .len ;
a32_mov (&nc ->code ,1 ,0 );
a32_movw (&nc ->code ,2 ,0 );
int64_t sl =nc ->code .len ;
a32_add (&nc ->code ,3 ,1 ,2 );
a32_ldrb (&nc ->code ,12 ,3 );
a32_cmp_i8 (&nc ->code ,12 ,0 );
int64_t se =nc ->code .len ;
a32_bcc (&nc ->code ,0 ,0 );
a32_add_i8 (&nc ->code ,2 ,2 ,1 );
a32_b (&nc ->code ,sl -nc ->code .len );
ByteBuf_patch_u32_le (&nc ->code ,se ,(int64_t )0x0A000000 |(((nc ->code .len -se -8 )/4 )&0xFFFFFF ));
a32_movw (&nc ->code ,0 ,1 );
a32_movw (&nc ->code ,7 ,4 );
a32_svc0 (&nc ->code );
a32_sub_i8 (&nc ->code ,13 ,13 ,4 );
a32_movw (&nc ->code ,2 ,10 );
a32_strb (&nc ->code ,2 ,13 );
a32_movw (&nc ->code ,0 ,1 );
a32_mov (&nc ->code ,1 ,13 );
a32_movw (&nc ->code ,2 ,1 );
a32_movw (&nc ->code ,7 ,4 );
a32_svc0 (&nc ->code );
a32_add_i8 (&nc ->code ,13 ,13 ,4 );
a32_bx_lr (&nc ->code );
while(nc ->pos <nc ->cnt ){
if(nc_eat (nc ,"import")){
while(nc ->pos <nc ->cnt &&!nc_eat (nc ,";")&&nc ->toks [nc ->pos ].line ==nc ->toks [nc ->pos -1 ].line )nc ->pos ++;
continue ;
}
if(nc_eat (nc ,"fn")){
char fnm [64 ];
strncpy (fnm ,nc ->toks [nc ->pos ++].text ,63 );
int64_t pc =0 ;
nc_eat (nc ,"(");
char pnm [16 ][64 ];
while(!nc_is (nc ,")")&&nc ->pos <nc ->cnt ){
strncpy (pnm [pc ++],nc ->toks [nc ->pos ++].text ,63 );
if(nc_eat (nc ,":"))nc ->pos ++;
nc_eat (nc ,",");
}
nc_eat (nc ,")");
if(nc_eat (nc ,"->"))nc ->pos ++;
if(nc_eat (nc ,";"))continue ;
strcpy (nc ->fn_names [nc ->fn_cnt ],fnm );
nc ->fn_offs [nc ->fn_cnt ++]=nc ->code .len ;
nc ->loc_cnt =0 ;
nc ->ret_cnt =0 ;
nc ->defer_cnt =0 ;
for(int64_t pi =0 ;
pi <pc ;
pi ++)nc_add_loc (nc ,pnm [pi ]);
a32_insn (&nc ->code ,(int64_t )0xE92D48F0 );
a32_imm32 (&nc ->code ,12 ,1024 );
a32_sub (&nc ->code ,13 ,13 ,12 );
a32_mov (&nc ->code ,11 ,13 );
for(int64_t p =0 ;
p <pc ;
p ++){
if(p <4 )a32_store_loc (nc ,p ,p );
else {
a32_ldr (&nc ->code ,12 ,11 ,1048 +(p -4 )*4 );
a32_store_loc (nc ,p ,12 );
}
}
a32_parse_block (nc ,sd );
a32_push0 (nc );
a32_emit_defers (nc ,sd );
a32_pop (nc ,0 );
nc ->defer_cnt =0 ;
int64_t ep =nc ->code .len ;
for(int64_t i =0 ;
i <nc ->ret_cnt ;
i ++)a32_patchj (nc ,nc ->ret_patches [i ],ep );
nc ->ret_cnt =0 ;
a32_mov (&nc ->code ,13 ,11 );
a32_imm32 (&nc ->code ,12 ,1024 );
a32_add (&nc ->code ,13 ,13 ,12 );
a32_insn (&nc ->code ,(int64_t )0xE8BD88F0 );
}
else nc ->pos ++;
}
for(int64_t c =0 ;
c <nc ->call_cnt ;
c ++){
int64_t to =0 ;
for(int64_t fi =0 ;
fi <nc ->fn_cnt ;
fi ++)if(strcmp (nc ->fn_names [fi ],nc ->call_target_fn [c ])==0 ){
to =nc ->fn_offs [fi ];
break ;
}
a32_patchj (nc ,nc ->call_patch_off [c ],to );
}
int64_t rb =nc ->code .len ;
for(int64_t i =0 ;
i <nc ->rodata .len ;
i ++)ByteBuf_u8 (&nc ->code ,nc ->rodata .data [i ]);
for(int64_t i =0 ;
i <nc ->str_cnt ;
i ++){
int64_t io =nc ->str_patch_off [i ];
int64_t reg =nc ->str_patch_end [i ];
int64_t rel =rb +nc ->str_ro_off [i ]-(io +16 );
ByteBuf_patch_u32_le (&nc ->code ,io ,(int64_t )0xE3000000 |(((rel >>12 )&0xF )<<16 )|((reg &15 )<<12 )|(rel &0xFFF ));
ByteBuf_patch_u32_le (&nc ->code ,io +4 ,(int64_t )0xE3400000 |(((rel >>28 )&0xF )<<16 )|((reg &15 )<<12 )|((rel >>16 )&0xFFF ));
}
bool res =emit_elf32_arm (&nc ->code ,out_path );
free (nc ->toks );
free (nc ->code .data );
free (nc ->rodata .data );
free (nc );
free (src );
return res ;
}
int64_t nan_pack_i48(int64_t v){
return (int64_t )(((uint64_t )0x7FF9000000000000 )|((uint64_t )v &(uint64_t )0xFFFFFFFFFFFF ));
}
int64_t nan_unpack_i48(int64_t v){
uint64_t r =(uint64_t )v &(uint64_t )0xFFFFFFFFFFFF ;
if(r &(uint64_t )0x800000000000 )r |=(uint64_t )0xFFFF000000000000 ;
return (int64_t )r ;
}
int64_t nvm_abc(int64_t op, int64_t a, int64_t b, int64_t c){
return (op &0xFF )|((a &0xFF )<<8 )|((b &0xFF )<<16 )|((c &0xFF )<<24 );
}
int64_t nvm_asbx(int64_t op, int64_t a, int64_t sbx){
return (op &0xFF )|((a &0xFF )<<8 )|((sbx &0xFFFF )<<16 );
}
typedef struct CpPool CpPool;
struct CpPool {
    int64_t count;
    int64_t* tags;
    char** strs;
    int64_t* idx1;
    int64_t* idx2;
    int64_t* ints;
    char* bsm_tmpl[64];
    int64_t bsm_cnt;
};
CpPool* cp_pool_new(int64_t cnt){
CpPool *cp =(CpPool *)calloc (1 ,sizeof (CpPool ));
int64_t n =cnt +4 ;
cp ->count =cnt ;
cp ->tags =(int64_t *)calloc ((size_t )n ,sizeof (int64_t ));
cp ->strs =(char **)calloc ((size_t )n ,sizeof (char *));
cp ->idx1 =(int64_t *)calloc ((size_t )n ,sizeof (int64_t ));
cp ->idx2 =(int64_t *)calloc ((size_t )n ,sizeof (int64_t ));
cp ->ints =(int64_t *)calloc ((size_t )n ,sizeof (int64_t ));
return cp ;
}
void cp_pool_free(CpPool* cp){
if(!cp )return ;
for(int64_t i =1 ;
i <cp ->count ;
i ++)if(cp ->strs [i ])free (cp ->strs [i ]);
free (cp ->tags );
free (cp ->strs );
free (cp ->idx1 );
free (cp ->idx2 );
free (cp ->ints );
free (cp );
}
typedef struct NvmProgram NvmProgram;
struct NvmProgram {
    int64_t* code;
    int64_t code_len;
    int64_t* consts;
    int64_t const_len;
    CpPool* cp;
    int64_t jit_ptr;
    int64_t jit_len;
    int64_t hot_count;
};
typedef struct NvmJarCtx NvmJarCtx;
struct NvmJarCtx {
    int64_t count;
    int64_t cap;
    char** cls_names;
    char** meth_names;
    char** descs;
    NvmProgram* progs;
};
void jctx_push(NvmJarCtx* ctx, char* cn, char* mn, char* ds, NvmProgram pg){
if(ctx ->count >=ctx ->cap ){
int64_t nc =ctx ->cap ?ctx ->cap *2 :64 ;
ctx ->cap =nc ;
ctx ->cls_names =(char **)realloc (ctx ->cls_names ,(size_t )nc *sizeof (char *));
ctx ->meth_names =(char **)realloc (ctx ->meth_names ,(size_t )nc *sizeof (char *));
ctx ->descs =(char **)realloc (ctx ->descs ,(size_t )nc *sizeof (char *));
ctx ->progs =(NvmProgram *)realloc (ctx ->progs ,(size_t )nc *sizeof (NvmProgram ));
}
int64_t i =ctx ->count ++;
ctx ->cls_names [i ]=cn ;
ctx ->meth_names [i ]=mn ;
ctx ->descs [i ]=ds ;
ctx ->progs [i ]=pg ;
}
typedef struct NvmScript NvmScript;
struct NvmScript {
    char path[256];
    int64_t last_mtime;
    NvmProgram prog;
};
int64_t jit_arm_src(ByteBuf* b, int64_t vr, int64_t sc){
if(vr <6 )return 20 +vr ;
a64_ldr (b ,sc ,19 ,vr *8 );
return sc ;
}
int64_t jit_arm_dst(int64_t vr, int64_t sc){
return (vr <6 )?(20 +vr ):sc ;
}
void jit_arm_commit(ByteBuf* b, int64_t vr, int64_t reg){
if(vr >=6 )a64_str (b ,reg ,19 ,vr *8 );
}
int64_t nvm_jit_compile(NvmProgram* prog){
#if defined(__arm__)
ByteBuf b32 =ByteBuf_new (8192 );
int64_t *po32 =(int64_t *)calloc ((size_t )(prog ->code_len +1 ),sizeof (int64_t ));
int64_t *fp32 =(int64_t *)calloc ((size_t )(prog ->code_len +16 ),sizeof (int64_t ));
int64_t *ft32 =(int64_t *)calloc ((size_t )(prog ->code_len +16 ),sizeof (int64_t ));
int64_t fc32 =0 ;
a32_insn (&b32 ,(int64_t )0xE92D41F0 );
a32_mov (&b32 ,8 ,0 );
for(int64_t k =0 ;
k <3 ;
k ++)a32_ldr (&b32 ,4 +k ,8 ,k *8 );
for(int64_t pc =0 ;
pc <prog ->code_len ;
pc ++){
po32 [pc ]=b32 .len ;
int64_t ins =prog ->code [pc ];
int64_t op =ins &0xFF ;
int64_t a =(ins >>8 )&0xFF ;
int64_t bb =(ins >>16 )&0xFF ;
int64_t c =(ins >>24 )&0xFF ;
int64_t sbx =(ins >>16 )&0xFFFF ;
if(sbx >=32768 )sbx -=65536 ;
if(op ==2 ){
int64_t rs =(bb <3 )?(4 +bb ):0 ;
if(bb >=3 )a32_ldr (&b32 ,0 ,8 ,bb *8 );
int64_t rd =(a <3 )?(4 +a ):0 ;
if(rd !=rs )a32_mov (&b32 ,rd ,rs );
if(a >=3 )a32_str (&b32 ,0 ,8 ,a *8 );
}
else if(op ==3 ){
int64_t rd =(a <3 )?(4 +a ):0 ;
a32_imm32 (&b32 ,rd ,sbx );
if(a >=3 )a32_str (&b32 ,0 ,8 ,a *8 );
}
else if(op ==0x10 ||op ==0x11 ||op ==0x12 ){
int64_t r1 =(bb <3 )?(4 +bb ):0 ;
if(bb >=3 )a32_ldr (&b32 ,0 ,8 ,bb *8 );
int64_t r2 =(c <3 )?(4 +c ):1 ;
if(c >=3 )a32_ldr (&b32 ,1 ,8 ,c *8 );
int64_t rd =(a <3 )?(4 +a ):0 ;
if(op ==0x10 )a32_add (&b32 ,rd ,r1 ,r2 );
else if(op ==0x11 )a32_sub (&b32 ,rd ,r1 ,r2 );
else a32_mul (&b32 ,rd ,r1 ,r2 );
if(a >=3 )a32_str (&b32 ,0 ,8 ,a *8 );
}
else if(op ==0x14 ){
int64_t rd =(a <3 )?(4 +a ):0 ;
if(a >=3 )a32_ldr (&b32 ,0 ,8 ,a *8 );
if(sbx >=0 &&sbx <256 )a32_add_i8 (&b32 ,rd ,rd ,sbx );
else {
a32_imm32 (&b32 ,1 ,sbx );
a32_add (&b32 ,rd ,rd ,1 );
}
if(a >=3 )a32_str (&b32 ,0 ,8 ,a *8 );
}
else if(op ==0x20 ||op ==0x21 ||op ==0x22 ){
int64_t r1 =(bb <3 )?(4 +bb ):0 ;
if(bb >=3 )a32_ldr (&b32 ,0 ,8 ,bb *8 );
int64_t r2 =(c <3 )?(4 +c ):1 ;
if(c >=3 )a32_ldr (&b32 ,1 ,8 ,c *8 );
int64_t rd =(a <3 )?(4 +a ):0 ;
a32_cmp (&b32 ,r1 ,r2 );
a32_cset (&b32 ,rd ,(op ==0x21 )?0 :(op ==0x22 ?12 :11 ));
if(a >=3 )a32_str (&b32 ,0 ,8 ,a *8 );
}
else if(op ==0x30 ){
fp32 [fc32 ]=b32 .len ;
ft32 [fc32 ++]=pc +1 +sbx ;
a32_b (&b32 ,0 );
}
else if(op ==0x31 ){
int64_t ra =(a <3 )?(4 +a ):0 ;
if(a >=3 )a32_ldr (&b32 ,0 ,8 ,a *8 );
a32_cmp_i8 (&b32 ,ra ,0 );
fp32 [fc32 ]=b32 .len ;
ft32 [fc32 ++]=pc +1 +sbx ;
a32_bcc (&b32 ,1 ,0 );
}
else if(op ==0x41 ||op ==0xFF ){
int64_t ra =(a <3 )?(4 +a ):0 ;
if(a >=3 )a32_ldr (&b32 ,0 ,8 ,a *8 );
if(ra !=0 )a32_mov (&b32 ,0 ,ra );
a32_insn (&b32 ,(int64_t )0xE1A01FC0 );
a32_insn (&b32 ,(int64_t )0xE8BD81F0 );
}
}
for(int64_t i =0 ;
i <fc32 ;
i ++){
int64_t po =fp32 [i ];
uint32_t orig =(uint32_t )ByteBuf_get_u32_le (&b32 ,po );
ByteBuf_patch_u32_le (&b32 ,po ,(int64_t )((orig &(uint32_t )0xFF000000 )|((uint32_t )((po32 [ft32 [i ]]-po -8 )/4 )&(uint32_t )0xFFFFFF )));
}
int64_t esz =((b32 .len +4095 )/4096 )*4096 ;
int64_t m32 =os_alloc_rw (esz );
memcpy ((void *)m32 ,b32 .data ,(size_t )b32 .len );
os_make_exec (m32 ,esz );
prog ->jit_ptr =m32 ;
prog ->jit_len =b32 .len ;
free (po32 );
free (fp32 );
free (ft32 );
free (b32 .data );
return m32 ;
#endif
for(int64_t k =0 ;
k <prog ->code_len ;
k ++){
int64_t op =prog ->code [k ]&0xFF ;
if(op >=0x50 )return 0 ;
}
ByteBuf b =ByteBuf_new (8192 );
int64_t *pc_off =(int64_t *)calloc ((size_t )(prog ->code_len +1 ),sizeof (int64_t ));
int64_t fix_patch [512 ];
int64_t fix_target [512 ];
int64_t fix_cnt =0 ;
bool is_arm =false ;
#if defined(__aarch64__)
is_arm =true ;
#endif
if(is_arm ){
a64_sub_imm (&b ,31 ,31 ,64 );
for(int64_t k =0 ;
k <7 ;
k ++)a64_str (&b ,19 +k ,31 ,k *8 );
a64_mov_rr (&b ,19 ,0 );
for(int64_t k =0 ;
k <6 ;
k ++)a64_ldr (&b ,20 +k ,19 ,k *8 );
}
else {
x64_push (&b ,3 );
x64_mov_rr (&b ,3 ,7 );
for(int64_t k =0 ;
k <4 ;
k ++)x64_mov_r_mem (&b ,8 +k ,3 ,k *8 );
}
for(int64_t pc =0 ;
pc <prog ->code_len ;
pc ++){
pc_off [pc ]=b .len ;
int64_t ins =prog ->code [pc ];
int64_t op =ins &0xFF ;
int64_t a =(ins >>8 )&0xFF ;
int64_t bb =(ins >>16 )&0xFF ;
int64_t c =(ins >>24 )&0xFF ;
int64_t sbx =(ins >>16 )&0xFFFF ;
if(sbx >=32768 )sbx -=65536 ;
if(is_arm ){
if(op ==2 ){
int64_t rs =jit_arm_src (&b ,bb ,0 );
int64_t rd =jit_arm_dst (a ,0 );
if(rd !=rs )a64_mov_rr (&b ,rd ,rs );
jit_arm_commit (&b ,a ,rd );
}
else if(op ==3 ){
int64_t rd =jit_arm_dst (a ,0 );
a64_mov_imm64 (&b ,rd ,sbx );
jit_arm_commit (&b ,a ,rd );
}
else if(op ==0x10 ||op ==0x11 ||op ==0x12 ){
int64_t r1 =jit_arm_src (&b ,bb ,0 );
int64_t r2 =jit_arm_src (&b ,c ,1 );
int64_t rd =jit_arm_dst (a ,0 );
if(op ==0x10 )a64_add_rrr (&b ,rd ,r1 ,r2 );
else if(op ==0x11 )a64_sub_rrr (&b ,rd ,r1 ,r2 );
else a64_mul_rrr (&b ,rd ,r1 ,r2 );
jit_arm_commit (&b ,a ,rd );
}
else if(op ==0x14 ){
int64_t rd =(a <6 )?(20 +a ):0 ;
if(a >=6 )a64_ldr (&b ,0 ,19 ,a *8 );
if(sbx >=0 &&sbx <4096 )a64_add_imm (&b ,rd ,rd ,sbx );
else if(sbx <0 &&-sbx <4096 )a64_sub_imm (&b ,rd ,rd ,-sbx );
else {
a64_mov_imm64 (&b ,1 ,sbx );
a64_add_rrr (&b ,rd ,rd ,1 );
}
jit_arm_commit (&b ,a ,rd );
}
else if(op ==0x20 ||op ==0x21 ||op ==0x22 ){
int64_t r1 =jit_arm_src (&b ,bb ,0 );
int64_t r2 =jit_arm_src (&b ,c ,1 );
int64_t rd =jit_arm_dst (a ,0 );
a64_cmp_rr (&b ,r1 ,r2 );
a64_cset (&b ,rd ,(op ==0x21 )?0 :(op ==0x22 ?0xC :0xB ));
jit_arm_commit (&b ,a ,rd );
}
else if(op ==0x30 ){
fix_patch [fix_cnt ]=b .len ;
fix_target [fix_cnt ++]=pc +1 +sbx ;
a64_b (&b ,0 );
}
else if(op ==0x31 ){
int64_t ra =jit_arm_src (&b ,a ,0 );
a64_cmp_imm (&b ,ra ,0 );
fix_patch [fix_cnt ]=b .len ;
fix_target [fix_cnt ++]=pc +1 +sbx ;
a64_b_cond (&b ,1 ,0 );
}
else if(op ==0x41 ||op ==0xFF ){
int64_t ra =jit_arm_src (&b ,a ,0 );
if(ra !=0 )a64_mov_rr (&b ,0 ,ra );
for(int64_t k =0 ;
k <7 ;
k ++)a64_ldr (&b ,19 +k ,31 ,k *8 );
a64_add_imm (&b ,31 ,31 ,64 );
a64_ret (&b );
}
}
else {
if(op ==2 ){
if(bb <4 )x64_mov_rr (&b ,0 ,8 +bb );
else x64_mov_r_mem (&b ,0 ,3 ,bb *8 );
if(a <4 )x64_mov_rr (&b ,8 +a ,0 );
else x64_mov_mem_r (&b ,3 ,a *8 ,0 );
}
else if(op ==3 ){
if(a <4 )x64_mov_r_imm32 (&b ,8 +a ,sbx );
else {
x64_mov_r_imm32 (&b ,0 ,sbx );
x64_mov_mem_r (&b ,3 ,a *8 ,0 );
}
}
else if(op ==0x10 ||op ==0x11 ||op ==0x12 ){
if(bb <4 )x64_mov_rr (&b ,0 ,8 +bb );
else x64_mov_r_mem (&b ,0 ,3 ,bb *8 );
if(c <4 )x64_mov_rr (&b ,1 ,8 +c );
else x64_mov_r_mem (&b ,1 ,3 ,c *8 );
if(op ==0x10 )x64_add_rr (&b ,0 ,1 );
else if(op ==0x11 )x64_sub_rr (&b ,0 ,1 );
else x64_imul_rr (&b ,0 ,1 );
if(a <4 )x64_mov_rr (&b ,8 +a ,0 );
else x64_mov_mem_r (&b ,3 ,a *8 ,0 );
}
else if(op ==0x14 ){
if(a <4 )x64_add_r_imm32 (&b ,8 +a ,sbx );
else x64_add_mem_imm32 (&b ,3 ,a *8 ,sbx );
}
else if(op ==0x20 ||op ==0x21 ||op ==0x22 ){
if(bb <4 )x64_mov_rr (&b ,0 ,8 +bb );
else x64_mov_r_mem (&b ,0 ,3 ,bb *8 );
if(c <4 )x64_mov_rr (&b ,1 ,8 +c );
else x64_mov_r_mem (&b ,1 ,3 ,c *8 );
x64_cmp_rr (&b ,0 ,1 );
x64_setcc_rax (&b ,(op ==0x21 )?0x94 :(op ==0x22 ?0x9F :0x9C ));
if(a <4 )x64_mov_rr (&b ,8 +a ,0 );
else x64_mov_mem_r (&b ,3 ,a *8 ,0 );
}
else if(op ==0x30 ){
fix_patch [fix_cnt ]=x64_jmp_rel32 (&b );
fix_target [fix_cnt ++]=pc +1 +sbx ;
}
else if(op ==0x31 ){
if(a <4 )x64_cmp_r_imm32 (&b ,8 +a ,0 );
else x64_cmp_mem_imm32 (&b ,3 ,a *8 ,0 );
fix_patch [fix_cnt ]=x64_jnz_rel32 (&b );
fix_target [fix_cnt ++]=pc +1 +sbx ;
}
else if(op ==0x41 ||op ==0xFF ){
if(a <4 )x64_mov_rr (&b ,0 ,8 +a );
else x64_mov_r_mem (&b ,0 ,3 ,a *8 );
x64_pop (&b ,3 );
x64_ret (&b );
}
}
}
for(int64_t i =0 ;
i <fix_cnt ;
i ++){
int64_t p_off =fix_patch [i ];
int64_t t_off =pc_off [fix_target [i ]];
if(is_arm ){
int64_t rel =(t_off -p_off )/4 ;
uint32_t orig =(uint32_t )ByteBuf_get_u32_le (&b ,p_off );
if((orig >>26 )==5 )ByteBuf_patch_u32_le (&b ,p_off ,(int64_t )((uint32_t )0x14000000 |((uint32_t )rel &(uint32_t )0x03FFFFFF )));
else ByteBuf_patch_u32_le (&b ,p_off ,(int64_t )((orig &(uint32_t )0xFF00001F )|(((uint32_t )rel &(uint32_t )0x7FFFF )<<5 )));
}
else ByteBuf_patch_u32_le (&b ,p_off ,t_off -(p_off +4 ));
}
int64_t exec_sz =((b .len +4095 )/4096 )*4096 ;
int64_t mem =os_alloc_rw (exec_sz );
memcpy ((void *)mem ,b .data ,(size_t )b .len );
os_make_exec (mem ,exec_sz );
prog ->jit_ptr =mem ;
prog ->jit_len =b .len ;
free (pc_off );
free (b .data );
return mem ;
}
void cp_method_info(CpPool* cp, int64_t mi, char** oc, char** on, char** od){
*oc ="";
*on ="";
*od ="";
if(!cp ||mi <=0 ||mi >=cp ->count )return ;
int64_t ci =cp ->idx1 [mi ];
int64_t ni =cp ->idx2 [mi ];
if(ci >0 &&ci <cp ->count &&cp ->idx1 [ci ]<cp ->count &&cp ->strs [cp ->idx1 [ci ]])*oc =cp ->strs [cp ->idx1 [ci ]];
if(ni >0 &&ni <cp ->count ){
if(cp ->idx1 [ni ]<cp ->count &&cp ->strs [cp ->idx1 [ni ]])*on =cp ->strs [cp ->idx1 [ni ]];
if(cp ->idx2 [ni ]<cp ->count &&cp ->strs [cp ->idx2 [ni ]])*od =cp ->strs [cp ->idx2 [ni ]];
}
}
int64_t cp_desc_nargs(char* desc){
if(!desc ||desc [0 ]!='(' )return 0 ;
int64_t n =0 ;
int64_t i =1 ;
while(desc [i ]&&desc [i ]!=')' ){
if(desc [i ]=='L' ){
while(desc [i ]&&desc [i ]!=';' )i ++;
n ++;
}
else if(desc [i ]=='[' ){
i ++;
continue ;
}
else n ++;
i ++;
}
return n ;
}
int64_t nvm_run_ctx(NvmProgram* prog, NvmJarCtx* jar_ctx, int64_t* init_args, int64_t nargs);
bool jpr_try_invoke(char* cls, char* meth, int64_t* regs, int64_t base, int64_t arg0, Arena* heap);
void nvm_shim_invoke(CpPool* cp, int64_t cpi, int64_t* regs, int64_t base, bool is_static, Arena* heap, NvmJarCtx* jctx){
char *cls ="";
char *meth ="";
char *desc ="";
cp_method_info (cp ,cpi ,&cls ,&meth ,&desc );
int64_t arg0 =is_static ?base :(base +1 );
if(jpr_try_invoke (cls ,meth ,regs ,base ,arg0 ,heap ))return ;
int64_t nargs =cp_desc_nargs (desc );
if(strcmp (cls ,"java/io/PrintStream")==0 &&strcmp (meth ,"println")==0 ){
if(strstr (desc ,"Ljava/lang/String;")){
char *s =(char *)regs [arg0 ];
printf ("%s\n",s ?s :"null");
}
else printf ("%lld\n",(long long )regs [arg0 ]);
return ;
}
if(strcmp (cls ,"java/lang/Math")==0 ){
int64_t a =regs [arg0 ];
int64_t b =regs [arg0 +1 ];
if(strcmp (meth ,"abs")==0 )regs [base ]=(a <0 )?-a :a ;
else if(strcmp (meth ,"max")==0 )regs [base ]=(a >b )?a :b ;
else if(strcmp (meth ,"min")==0 )regs [base ]=(a <b )?a :b ;
return ;
}
if(strcmp (cls ,"java/lang/Integer")==0 &&strcmp (meth ,"parseInt")==0 ){
regs [base ]=(int64_t )strtoll ((char *)regs [arg0 ],0 ,10 );
return ;
}
if(strcmp (cls ,"java/lang/StringBuilder")==0 ){
if(strcmp (meth ,"<init>")==0 ){
char *sb =(char *)Arena_alloc (heap ,512 );
sb [0 ]='\0' ;
regs [base ]=(int64_t )sb ;
}
else if(strcmp (meth ,"append")==0 ){
char *sb =(char *)regs [base ];
if(sb ){
if(strstr (desc ,"Ljava/lang/String;")){
char *s =(char *)regs [arg0 ];
if(s )strncat (sb ,s ,500 -strlen (sb ));
}
else {
char t [32 ];
snprintf (t ,32 ,"%lld",(long long )regs [arg0 ]);
strncat (sb ,t ,500 -strlen (sb ));
}
}
regs [base ]=(int64_t )sb ;
}
else if(strcmp (meth ,"toString")==0 )regs [base ]=regs [base ];
return ;
}
if(strcmp (cls ,"java/util/ArrayList")==0 ){
if(strcmp (meth ,"<init>")==0 ){
int64_t p =Arena_alloc (heap ,8 *66 );
mem_set_i64 (p ,0 ,0 );
mem_set_i64 (p ,1 ,64 );
regs [base ]=p ;
}
else if(strcmp (meth ,"add")==0 ){
int64_t p =regs [base ];
int64_t l =mem_i64_at (p ,0 );
if(l <64 ){
mem_set_i64 (p ,2 +l ,regs [arg0 ]);
mem_set_i64 (p ,0 ,l +1 );
}
regs [base ]=1 ;
}
else if(strcmp (meth ,"get")==0 )regs [base ]=mem_i64_at (regs [base ],2 +regs [arg0 ]);
else if(strcmp (meth ,"size")==0 )regs [base ]=mem_i64_at (regs [base ],0 );
return ;
}
if(strcmp (cls ,"java/util/HashMap")==0 ||strcmp (cls ,"java/util/Map")==0 ){
if(strcmp (meth ,"<init>")==0 ){
int64_t p =Arena_alloc (heap ,8 *129 );
mem_set_i64 (p ,0 ,0 );
regs [base ]=p ;
}
else if(strcmp (meth ,"put")==0 ){
int64_t p =regs [base ];
int64_t l =mem_i64_at (p ,0 );
if(l <64 ){
mem_set_i64 (p ,1 +l *2 ,regs [arg0 ]);
mem_set_i64 (p ,2 +l *2 ,regs [arg0 +1 ]);
mem_set_i64 (p ,0 ,l +1 );
}
regs [base ]=regs [arg0 +1 ];
}
else if(strcmp (meth ,"get")==0 ){
int64_t p =regs [base ];
int64_t l =mem_i64_at (p ,0 );
regs [base ]=0 ;
for(int64_t i =0 ;
i <l ;
i ++)if(mem_i64_at (p ,1 +i *2 )==regs [arg0 ])regs [base ]=mem_i64_at (p ,2 +i *2 );
}
else if(strcmp (meth ,"size")==0 )regs [base ]=mem_i64_at (regs [base ],0 );
return ;
}
if(strcmp (cls ,"java/lang/String")==0 ){
char *str =(char *)regs [base ];
if(strcmp (meth ,"length")==0 )regs [base ]=str ?(int64_t )strlen (str ):0 ;
else if(strcmp (meth ,"equals")==0 ){
char *o =(char *)regs [arg0 ];
regs [base ]=(str &&o &&strcmp (str ,o )==0 )?1 :0 ;
}
return ;
}
if(strcmp (cls ,"java/util/List")==0 ){
if(strcmp (meth ,"add")==0 ){
int64_t p =regs [base ];
int64_t l =mem_i64_at (p ,0 );
if(l <64 ){
mem_set_i64 (p ,2 +l ,regs [arg0 ]);
mem_set_i64 (p ,0 ,l +1 );
}
regs [base ]=1 ;
}
else if(strcmp (meth ,"get")==0 )regs [base ]=mem_i64_at (regs [base ],2 +regs [arg0 ]);
else if(strcmp (meth ,"size")==0 )regs [base ]=mem_i64_at (regs [base ],0 );
return ;
}
if(jctx ){
int64_t tot =is_static ?nargs :(nargs +1 );
for(int64_t k =0 ;
k <jctx ->count ;
k ++){
if(strcmp (jctx ->cls_names [k ],cls )==0 &&strcmp (jctx ->meth_names [k ],meth )==0 &&strcmp (jctx ->descs [k ],desc )==0 ){
regs [base ]=nvm_run_ctx (&jctx ->progs [k ],jctx ,&regs [base ],tot );
return ;
}
}
}
}
int64_t nvm_run_ctx(NvmProgram* prog, NvmJarCtx* jar_ctx, int64_t* init_args, int64_t nargs){
if(prog ->jit_ptr !=0 ){
int64_t rf [256 ];
memset (rf ,0 ,sizeof (rf ));
for(int64_t i =0 ;
i <nargs &&i <64 ;
i ++)rf [i ]=init_args [i ];
return os_call_jit (prog ->jit_ptr ,(int64_t )rf );
}
int64_t regs [256 ];
memset (regs ,0 ,sizeof (regs ));
for(int64_t i =0 ;
i <nargs &&i <64 ;
i ++)regs [i ]=init_args [i ];
Arena heap =Arena_new (1048576 );
int64_t pc =0 ;
int64_t ins =0 ;
void *disp [256 ];
for(int k =0 ;
k <256 ;
k ++)disp [k ]=&&L_HALT ;
disp [1 ]=&&L_NOP ;
disp [2 ]=&&L_MOV ;
disp [3 ]=&&L_LOAD_I16 ;
disp [4 ]=&&L_LOAD_K ;
disp [0x10 ]=&&L_ADD_I ;
disp [0x11 ]=&&L_SUB_I ;
disp [0x12 ]=&&L_MUL_I ;
disp [0x13 ]=&&L_DIV_I ;
disp [0x14 ]=&&L_ADD_I16 ;
disp [0x20 ]=&&L_CMP_LT ;
disp [0x21 ]=&&L_CMP_EQ ;
disp [0x22 ]=&&L_CMP_GT ;
disp [0x30 ]=&&L_JMP ;
disp [0x31 ]=&&L_JMP_IF ;
disp [0x35 ]=&&L_LOOP_HDR ;
disp [0x41 ]=&&L_RET ;
disp [0x48 ]=&&L_ARENA_ALLOC ;
disp [0x50 ]=&&L_SAY ;
disp [0x60 ]=&&L_J_GETSTATIC ;
disp [0x61 ]=&&L_J_INVOKE ;
disp [0x62 ]=&&L_J_NEW ;
disp [0x63 ]=&&L_J_INVOKESTATIC ;
disp [0x64 ]=&&L_J_GETFLD ;
disp [0x65 ]=&&L_J_PUTFLD ;
disp [0x66 ]=&&L_J_NEWARR ;
disp [0x67 ]=&&L_J_IALOAD ;
disp [0x68 ]=&&L_J_IASTORE ;
disp [0x69 ]=&&L_J_ARRLEN ;
disp [0x6A ]=&&L_J_CONCAT ;
disp [0xFF ]=&&L_HALT ;
if(prog ->code_len ==0 )return 0 ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_NOP :if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_MOV :regs [(ins >>8 )&0xFF ]=regs [(ins >>16 )&0xFF ];
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_LOAD_I16 :{
int64_t v =(ins >>16 )&0xFFFF ;
if(v >=32768 )v -=65536 ;
regs [(ins >>8 )&0xFF ]=v ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_LOAD_K :regs [(ins >>8 )&0xFF ]=prog ->consts [(ins >>16 )&0xFFFF ];
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_ADD_I :regs [(ins >>8 )&0xFF ]=regs [(ins >>16 )&0xFF ]+regs [(ins >>24 )&0xFF ];
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_SUB_I :regs [(ins >>8 )&0xFF ]=regs [(ins >>16 )&0xFF ]-regs [(ins >>24 )&0xFF ];
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_MUL_I :regs [(ins >>8 )&0xFF ]=regs [(ins >>16 )&0xFF ]*regs [(ins >>24 )&0xFF ];
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_DIV_I :{
int64_t d =regs [(ins >>24 )&0xFF ];
regs [(ins >>8 )&0xFF ]=d ?(regs [(ins >>16 )&0xFF ]/d ):0 ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_ADD_I16 :{
int64_t v =(ins >>16 )&0xFFFF ;
if(v >=32768 )v -=65536 ;
regs [(ins >>8 )&0xFF ]+=v ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_CMP_LT :regs [(ins >>8 )&0xFF ]=regs [(ins >>16 )&0xFF ]<regs [(ins >>24 )&0xFF ]?1 :0 ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_CMP_EQ :regs [(ins >>8 )&0xFF ]=regs [(ins >>16 )&0xFF ]==regs [(ins >>24 )&0xFF ]?1 :0 ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_CMP_GT :regs [(ins >>8 )&0xFF ]=regs [(ins >>16 )&0xFF ]>regs [(ins >>24 )&0xFF ]?1 :0 ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_JMP :{
int64_t s =(ins >>16 )&0xFFFF ;
if(s >=32768 )s -=65536 ;
pc +=s ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_JMP_IF :{
int64_t s =(ins >>16 )&0xFFFF ;
if(s >=32768 )s -=65536 ;
if(regs [(ins >>8 )&0xFF ]!=0 )pc +=s ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_LOOP_HDR :prog ->hot_count ++;
if(prog ->hot_count ==64 &&prog ->jit_ptr ==0 )nvm_jit_compile (prog );
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_ARENA_ALLOC :regs [(ins >>8 )&0xFF ]=Arena_alloc (&heap ,(ins >>16 )&0xFFFF );
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_SAY :println (regs [(ins >>8 )&0xFF ]);
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_J_GETSTATIC :regs [(ins >>8 )&0xFF ]=(ins >>16 )&0xFFFF ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_J_INVOKE :nvm_shim_invoke (prog ->cp ,(ins >>16 )&0xFFFF ,regs ,(ins >>8 )&0xFF ,false ,&heap ,jar_ctx );
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_J_INVOKESTATIC :nvm_shim_invoke (prog ->cp ,(ins >>16 )&0xFFFF ,regs ,(ins >>8 )&0xFF ,true ,&heap ,jar_ctx );
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_J_NEW :regs [(ins >>8 )&0xFF ]=Arena_alloc (&heap ,256 );
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
L_J_GETFLD :{
int64_t obj =regs [(ins >>8 )&0xFF ];
regs [(ins >>8 )&0xFF ]=obj ?mem_i64_at (obj ,((ins >>16 )&0xFFFF )%32 ):0 ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_J_PUTFLD :{
int64_t obj =regs [(ins >>8 )&0xFF ];
int64_t val =regs [((ins >>8 )&0xFF )+1 ];
if(obj )mem_set_i64 (obj ,((ins >>16 )&0xFFFF )%32 ,val );
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_J_NEWARR :{
int64_t len =regs [(ins >>8 )&0xFF ];
int64_t p =Arena_alloc (&heap ,(len +1 )*8 );
mem_set_i64 (p ,0 ,len );
regs [(ins >>8 )&0xFF ]=p ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_J_IALOAD :{
int64_t a =regs [(ins >>16 )&0xFF ];
int64_t idx =regs [(ins >>24 )&0xFF ];
regs [(ins >>8 )&0xFF ]=a ?mem_i64_at (a ,1 +idx ):0 ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_J_IASTORE :{
int64_t a =regs [(ins >>8 )&0xFF ];
int64_t idx =regs [(ins >>16 )&0xFF ];
int64_t val =regs [(ins >>24 )&0xFF ];
if(a )mem_set_i64 (a ,1 +idx ,val );
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_J_ARRLEN :{
int64_t a =regs [(ins >>8 )&0xFF ];
regs [(ins >>8 )&0xFF ]=a ?mem_i64_at (a ,0 ):0 ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_J_CONCAT :{
int64_t cpi =(ins >>16 )&0xFFFF ;
int64_t base =(ins >>8 )&0xFF ;
CpPool *cp =prog ->cp ;
char *out =(char *)Arena_alloc (&heap ,512 );
out [0 ]='\0' ;
if(cp &&cpi <cp ->count ){
int64_t bsm_i =cp ->idx1 [cpi ];
int64_t nat =cp ->idx2 [cpi ];
char *tmpl =(bsm_i >=0 &&bsm_i <cp ->bsm_cnt )?cp ->bsm_tmpl [bsm_i ]:0 ;
char *md =(nat <cp ->count &&cp ->idx2 [nat ]<cp ->count &&cp ->strs [cp ->idx2 [nat ]])?cp ->strs [cp ->idx2 [nat ]]:"";
if(tmpl ){
int64_t ai =0 ;
int64_t k =1 ;
for(int64_t ti =0 ;
tmpl [ti ];
ti ++){
if(tmpl [ti ]==1 &&md [k ]&&md [k ]!=')' ){
if(md [k ]=='L' ){
char *sv =(char *)(uintptr_t )regs [base +ai ];
if(sv )strncat (out ,sv ,500 -strlen (out ));
while(md [k ]&&md [k ]!=';' )k ++;
}
else {
char t [32 ];
snprintf (t ,32 ,"%lld",(long long )regs [base +ai ]);
strncat (out ,t ,500 -strlen (out ));
}
ai ++;
k ++;
}
else {
size_t ol =strlen (out );
if(ol <500 ){
out [ol ]=tmpl [ti ];
out [ol +1 ]=0 ;
}
}
}
}
else {
int64_t ai =0 ;
int64_t k =1 ;
while(md [k ]&&md [k ]!=')' ){
if(md [k ]=='L' ){
char *sv =(char *)(uintptr_t )regs [base +ai ];
if(sv )strncat (out ,sv ,500 -strlen (out ));
while(md [k ]&&md [k ]!=';' )k ++;
}
else {
char t [32 ];
snprintf (t ,32 ,"%lld",(long long )regs [base +ai ]);
strncat (out ,t ,500 -strlen (out ));
}
ai ++;
k ++;
}
}
}
regs [base ]=(int64_t )out ;
if(pc >=prog ->code_len )goto L_DONE ;
ins =prog ->code [pc ++];
goto *disp [ins &0xFF ];
}
L_RET :L_HALT :return regs [(ins >>8 )&0xFF ];
L_DONE :return 0 ;
}
int64_t nvm_run(NvmProgram* prog){
return nvm_run_ctx (prog ,0 ,0 ,0 );
}
bool nvm_save_cache(char* path, NvmProgram* prog, int64_t src_hash){
ByteBuf out =ByteBuf_new (64 +prog ->code_len *4 +prog ->jit_len );
int64_t arch_id =1 ;
#if defined(__aarch64__)
arch_id =2 ;
#endif
ByteBuf_u32_le (&out ,(int64_t )0x434D564E );
ByteBuf_u32_le (&out ,(1 <<16 )|arch_id );
ByteBuf_u64_le (&out ,src_hash );
ByteBuf_u32_le (&out ,prog ->code_len );
ByteBuf_u32_le (&out ,prog ->jit_len );
for(int64_t i =0 ;
i <prog ->code_len ;
i ++)ByteBuf_u32_le (&out ,prog ->code [i ]);
for(int64_t i =0 ;
i <prog ->jit_len ;
i ++)ByteBuf_u8 (&out ,mem_u8_at (prog ->jit_ptr ,i ));
bool ok_w =ByteBuf_write_exec (&out ,path );
free (out .data );
return ok_w ;
}
bool nvm_load_cache(char* path, NvmProgram* prog){
FILE *f =fopen (path ,"rb");
if(!f )return false ;
fseek (f ,0 ,SEEK_END );
long sz =ftell (f );
fseek (f ,0 ,SEEK_SET );
uint8_t *raw =(uint8_t *)malloc ((size_t )sz );
fread (raw ,1 ,(size_t )sz ,f );
fclose (f );
ByteBuf b =ByteBuf_from_raw ((int64_t )raw ,(int64_t )sz );
if(ByteBuf_get_u32_le (&b ,0 )!=(int64_t )0x434D564E ){
free (raw );
return false ;
}
int64_t clen =ByteBuf_get_u32_le (&b ,16 );
int64_t jlen =ByteBuf_get_u32_le (&b ,20 );
prog ->code_len =clen ;
prog ->code =(int64_t *)malloc ((size_t )clen *sizeof (int64_t ));
int64_t off =24 ;
for(int64_t i =0 ;
i <clen ;
i ++){
prog ->code [i ]=ByteBuf_get_u32_le (&b ,off );
off +=4 ;
}
if(jlen >0 ){
int64_t es =((jlen +4095 )/4096 )*4096 ;
int64_t mem =os_alloc_rw (es );
memcpy ((void *)mem ,raw +off ,(size_t )jlen );
os_make_exec (mem ,es );
prog ->jit_ptr =mem ;
prog ->jit_len =jlen ;
}
free (raw );
return true ;
}
bool nvm_compile_jpp(char* src_path, NvmProgram* out_prog){
FILE *f =fopen (src_path ,"rb");
if(!f )return false ;
fseek (f ,0 ,SEEK_END );
long sz =ftell (f );
fseek (f ,0 ,SEEK_SET );
char *src =(char *)malloc ((size_t )sz +1 );
fread (src ,1 ,(size_t )sz ,f );
src [sz ]='\0' ;
fclose (f );
NatTok *toks =(NatTok *)calloc (4096 ,sizeof (NatTok ));
int64_t cnt =nat_tokenize (src ,toks );
int64_t *code =(int64_t *)calloc (2048 ,sizeof (int64_t ));
int64_t clen =0 ;
char lnames [64 ][64 ];
int64_t lcnt =0 ;
int64_t p =0 ;
while(p <cnt ){
if(strcmp (toks [p ].text ,"let")==0 ||strcmp (toks [p ].text ,"mut")==0 ){
p ++;
if(strcmp (toks [p ].text ,"mut")==0 )p ++;
char vn [64 ];
strncpy (vn ,toks [p ++].text ,63 );
if(strcmp (toks [p ].text ,":")==0 )p +=2 ;
if(strcmp (toks [p ].text ,"=")==0 )p ++;
int64_t r =lcnt ;
int64_t fd =-1 ;
for(int64_t k =0 ;
k <lcnt ;
k ++)if(strcmp (lnames [k ],vn )==0 )fd =k ;
if(fd >=0 )r =fd ;
else strncpy (lnames [lcnt ++],vn ,63 );
if(toks [p ].kind ==2 )code [clen ++]=nvm_asbx (3 ,r ,toks [p ++].ival );
if(p <cnt &&strcmp (toks [p ].text ,";")==0 )p ++;
continue ;
}
if(strcmp (toks [p ].text ,"for")==0 ){
p ++;
char iv [64 ];
strncpy (iv ,toks [p ++].text ,63 );
p ++;
int64_t sv =toks [p ++].ival ;
p ++;
int64_t ev =toks [p ++].ival ;
int64_t ri =lcnt ;
strncpy (lnames [lcnt ++],iv ,63 );
int64_t rend =lcnt ;
strncpy (lnames [lcnt ++],"_end",63 );
int64_t rtmp =lcnt ;
strncpy (lnames [lcnt ++],"_t",63 );
code [clen ++]=nvm_asbx (3 ,ri ,sv );
code [clen ++]=nvm_asbx (3 ,rend ,ev );
int64_t ltop =clen ;
code [clen ++]=nvm_abc (0x20 ,rtmp ,ri ,rend );
code [clen ++]=nvm_asbx (0x31 ,rtmp ,1 );
int64_t je =clen ;
code [clen ++]=nvm_asbx (0x30 ,0 ,0 );
if(strcmp (toks [p ].text ,"\x7b")==0 )p ++;
while(p <cnt &&strcmp (toks [p ].text ,"\x7d")!=0 ){
if(toks [p ].kind ==1 &&strcmp (toks [p +1 ].text ,"=")==0 ){
int64_t rd =-1 ;
for(int64_t k =0 ;
k <lcnt ;
k ++)if(strcmp (lnames [k ],toks [p ].text )==0 )rd =k ;
p +=2 ;
int64_t r1 =-1 ;
for(int64_t k =0 ;
k <lcnt ;
k ++)if(strcmp (lnames [k ],toks [p ].text )==0 )r1 =k ;
p ++;
char op [4 ];
strcpy (op ,toks [p ++].text );
int64_t r2 =-1 ;
for(int64_t k =0 ;
k <lcnt ;
k ++)if(strcmp (lnames [k ],toks [p ].text )==0 )r2 =k ;
p ++;
if(rd >=0 &&r1 >=0 &&r2 >=0 )code [clen ++]=nvm_abc (strcmp (op ,"+")==0 ?0x10 :(strcmp (op ,"-")==0 ?0x11 :0x12 ),rd ,r1 ,r2 );
if(strcmp (toks [p ].text ,";")==0 )p ++;
}
else p ++;
}
if(strcmp (toks [p ].text ,"\x7d")==0 )p ++;
code [clen ++]=nvm_asbx (0x14 ,ri ,1 );
code [clen ++]=nvm_asbx (0x30 ,0 ,ltop -(clen +1 ));
code [je ]=(code [je ]&0xFFFF )|(((clen -(je +1 ))&0xFFFF )<<16 );
continue ;
}
if(strcmp (toks [p ].text ,"return")==0 ){
p ++;
int64_t r =0 ;
for(int64_t k =0 ;
k <lcnt ;
k ++)if(strcmp (lnames [k ],toks [p ].text )==0 )r =k ;
code [clen ++]=nvm_abc (0x41 ,r ,0 ,0 );
break ;
}
p ++;
}
if(clen ==0 ||(code [clen -1 ]&0xFF )!=0x41 )code [clen ++]=nvm_abc (0x41 ,0 ,0 ,0 );
memset (out_prog ,0 ,sizeof (NvmProgram ));
out_prog ->code =code ;
out_prog ->code_len =clen ;
nvm_jit_compile (out_prog );
free (toks );
free (src );
return true ;
}
NvmScript NvmScript_open(char* path){
NvmScript s ;
memset (&s ,0 ,sizeof (NvmScript ));
strncpy (s .path ,path ,255 );
struct stat st ;
if(stat (path ,&st )==0 )s .last_mtime =(int64_t )st .st_mtime ;
nvm_compile_jpp (path ,&s .prog );
return s ;
}
bool NvmScript_reload(NvmScript* s){
struct stat st ;
if(stat (s ->path ,&st )!=0 )return false ;
if((int64_t )st .st_mtime !=s ->last_mtime ){
s ->last_mtime =(int64_t )st .st_mtime ;
nvm_compile_jpp (s ->path ,&s ->prog );
return true ;
}
return false ;
}
typedef struct HuffTree HuffTree;
struct HuffTree {
    int64_t counts[16];
    int64_t symbols[320];
};
typedef struct BitStream BitStream;
struct BitStream {
    uint8_t* data;
    int64_t len;
    int64_t byte_pos;
    int64_t bit_buf;
    int64_t bit_cnt;
};
int64_t bs_bits(BitStream* bs, int64_t n){
while(bs ->bit_cnt <n ){
int64_t nb =(bs ->byte_pos <bs ->len )?(int64_t )bs ->data [bs ->byte_pos ++]:0 ;
bs ->bit_buf |=(nb <<bs ->bit_cnt );
bs ->bit_cnt +=8 ;
}
int64_t v =bs ->bit_buf &(((int64_t )1 <<n )-1 );
bs ->bit_buf >>=n ;
bs ->bit_cnt -=n ;
return v ;
}
void huff_build(HuffTree* t, int64_t* lengths, int64_t num){
memset (t ->counts ,0 ,sizeof (t ->counts ));
for(int64_t i =0 ;
i <num ;
i ++)t ->counts [lengths [i ]]++;
t ->counts [0 ]=0 ;
int64_t offs [16 ];
offs [0 ]=0 ;
for(int64_t l =1 ;
l <16 ;
l ++)offs [l ]=offs [l -1 ]+t ->counts [l -1 ];
for(int64_t s =0 ;
s <num ;
s ++)if(lengths [s ]!=0 )t ->symbols [offs [lengths [s ]]++]=s ;
}
int64_t huff_decode(BitStream* bs, HuffTree* t){
int64_t code =0 ;
int64_t first =0 ;
int64_t index =0 ;
for(int64_t l =1 ;
l <=15 ;
l ++){
code |=bs_bits (bs ,1 );
int64_t cnt =t ->counts [l ];
if(code -cnt <first )return t ->symbols [index +(code -first )];
index +=cnt ;
first +=cnt ;
first <<=1 ;
code <<=1 ;
}
return -1 ;
}
bool zip_inflate(uint8_t* src, int64_t comp_len, ByteBuf* out_buf){
static int64_t lb [29 ]={
3 ,4 ,5 ,6 ,7 ,8 ,9 ,10 ,11 ,13 ,15 ,17 ,19 ,23 ,27 ,31 ,35 ,43 ,51 ,59 ,67 ,83 ,99 ,115 ,131 ,163 ,195 ,227 ,258 }
;
static int64_t le [29 ]={
0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,1 ,1 ,1 ,2 ,2 ,2 ,2 ,3 ,3 ,3 ,3 ,4 ,4 ,4 ,4 ,5 ,5 ,5 ,5 ,0 }
;
static int64_t db [30 ]={
1 ,2 ,3 ,4 ,5 ,7 ,9 ,13 ,17 ,25 ,33 ,49 ,65 ,97 ,129 ,193 ,257 ,385 ,513 ,769 ,1025 ,1537 ,2049 ,3073 ,4097 ,6145 ,8193 ,12289 ,16385 ,24577 }
;
static int64_t de [30 ]={
0 ,0 ,0 ,0 ,1 ,1 ,2 ,2 ,3 ,3 ,4 ,4 ,5 ,5 ,6 ,6 ,7 ,7 ,8 ,8 ,9 ,9 ,10 ,10 ,11 ,11 ,12 ,12 ,13 ,13 }
;
static int64_t co [19 ]={
16 ,17 ,18 ,0 ,8 ,7 ,9 ,6 ,10 ,5 ,11 ,4 ,12 ,3 ,13 ,2 ,14 ,1 ,15 }
;
BitStream bs ={
src ,comp_len ,0 ,0 ,0 }
;
int64_t bf =0 ;
while(bf ==0 ){
bf =bs_bits (&bs ,1 );
int64_t bt =bs_bits (&bs ,2 );
if(bt ==0 ){
bs .bit_buf =0 ;
bs .bit_cnt =0 ;
int64_t ul =(int64_t )bs .data [bs .byte_pos ]|((int64_t )bs .data [bs .byte_pos +1 ]<<8 );
bs .byte_pos +=4 ;
for(int64_t i =0 ;
i <ul ;
i ++)ByteBuf_u8 (out_buf ,(int64_t )bs .data [bs .byte_pos ++]);
}
else if(bt ==1 ||bt ==2 ){
HuffTree lt ;
HuffTree dt ;
int64_t lens [320 ];
if(bt ==1 ){
for(int64_t i =0 ;
i <=143 ;
i ++)lens [i ]=8 ;
for(int64_t i =144 ;
i <=255 ;
i ++)lens [i ]=9 ;
for(int64_t i =256 ;
i <=279 ;
i ++)lens [i ]=7 ;
for(int64_t i =280 ;
i <=287 ;
i ++)lens [i ]=8 ;
huff_build (&lt ,lens ,288 );
for(int64_t i =0 ;
i <32 ;
i ++)lens [i ]=5 ;
huff_build (&dt ,lens ,32 );
}
else {
int64_t hl =bs_bits (&bs ,5 )+257 ;
int64_t hd =bs_bits (&bs ,5 )+1 ;
int64_t hc =bs_bits (&bs ,4 )+4 ;
int64_t cl [19 ];
memset (cl ,0 ,sizeof (cl ));
for(int64_t i =0 ;
i <hc ;
i ++)cl [co [i ]]=bs_bits (&bs ,3 );
HuffTree ct ;
huff_build (&ct ,cl ,19 );
int64_t ix =0 ;
while(ix <hl +hd ){
int64_t s =huff_decode (&bs ,&ct );
if(s <16 )lens [ix ++]=s ;
else {
int64_t r =0 ;
int64_t v =0 ;
if(s ==16 ){
v =lens [ix -1 ];
r =3 +bs_bits (&bs ,2 );
}
else if(s ==17 )r =3 +bs_bits (&bs ,3 );
else r =11 +bs_bits (&bs ,7 );
while(r -->0 )lens [ix ++]=v ;
}
}
huff_build (&lt ,lens ,hl );
huff_build (&dt ,lens +hl ,hd );
}
while(true ){
int64_t s =huff_decode (&bs ,&lt );
if(s <256 )ByteBuf_u8 (out_buf ,s );
else if(s ==256 )break ;
else {
int64_t lc =s -257 ;
int64_t ml =lb [lc ]+bs_bits (&bs ,le [lc ]);
int64_t dc =huff_decode (&bs ,&dt );
int64_t di =db [dc ]+bs_bits (&bs ,de [dc ]);
int64_t sp =out_buf ->len -di ;
for(int64_t k =0 ;
k <ml ;
k ++)ByteBuf_u8 (out_buf ,(int64_t )out_buf ->data [sp +k ]);
}
}
}
else return false ;
}
return true ;
}
NvmProgram jvm_translate_code(ByteBuf* cls, CpPool* cp, int64_t code_off, int64_t code_len, int64_t max_locals){
int64_t *out =(int64_t *)calloc ((size_t )(code_len *2 +16 ),sizeof (int64_t ));
int64_t *consts =(int64_t *)calloc ((size_t )((cp ?cp ->count :16 )+16 ),sizeof (int64_t ));
int64_t *pc_map =(int64_t *)calloc ((size_t )(code_len +1 ),sizeof (int64_t ));
int64_t *exp_sp =(int64_t *)malloc ((size_t )(code_len +1 )*sizeof (int64_t ));
for(int64_t k =0 ;
k <=code_len ;
k ++)exp_sp [k ]=-1 ;
int64_t *fix_idx =(int64_t *)calloc ((size_t )(code_len +16 ),sizeof (int64_t ));
int64_t *fix_tgt =(int64_t *)calloc ((size_t )(code_len +16 ),sizeof (int64_t ));
int64_t fix_cnt =0 ;
int64_t olen =0 ;
int64_t clen_k =0 ;
int64_t sp =max_locals ;
int64_t i =0 ;
while(i <code_len ){
if(exp_sp [i ]>=0 )sp =exp_sp [i ];
pc_map [i ]=olen ;
int64_t op =ByteBuf_get_u8 (cls ,code_off +i );
if(op ==0x01 ){
out [olen ++]=nvm_asbx (3 ,sp ++,0 );
i +=1 ;
}
else if(op >=0x02 &&op <=0x08 ){
out [olen ++]=nvm_asbx (3 ,sp ++,op -0x03 );
i +=1 ;
}
else if(op ==0x10 ){
int64_t v =ByteBuf_get_u8 (cls ,code_off +i +1 );
if(v >=128 )v -=256 ;
out [olen ++]=nvm_asbx (3 ,sp ++,v );
i +=2 ;
}
else if(op ==0x11 ){
out [olen ++]=nvm_asbx (3 ,sp ++,ByteBuf_get_i16_be (cls ,code_off +i +1 ));
i +=3 ;
}
else if(op ==0x12 ||op ==0x13 ){
int64_t cpi =(op ==0x12 )?ByteBuf_get_u8 (cls ,code_off +i +1 ):ByteBuf_get_u16_be (cls ,code_off +i +1 );
int64_t kv =0 ;
if(cp &&cpi <cp ->count ){
if(cp ->tags [cpi ]==3 )kv =cp ->ints [cpi ];
else if(cp ->tags [cpi ]==8 &&cp ->idx1 [cpi ]<cp ->count )kv =(int64_t )cp ->strs [cp ->idx1 [cpi ]];
}
consts [clen_k ]=kv ;
out [olen ++]=nvm_asbx (4 ,sp ++,clen_k ++);
i +=(op ==0x12 )?2 :3 ;
}
else if(op ==0x15 ||op ==0x19 ){
out [olen ++]=nvm_abc (2 ,sp ++,ByteBuf_get_u8 (cls ,code_off +i +1 ),0 );
i +=2 ;
}
else if(op >=0x1A &&op <=0x1D ){
out [olen ++]=nvm_abc (2 ,sp ++,op -0x1A ,0 );
i +=1 ;
}
else if(op >=0x2A &&op <=0x2D ){
out [olen ++]=nvm_abc (2 ,sp ++,op -0x2A ,0 );
i +=1 ;
}
else if(op ==0x2E ){
out [olen ++]=nvm_abc (0x67 ,sp -2 ,sp -2 ,sp -1 );
sp --;
i +=1 ;
}
else if(op ==0x36 ||op ==0x3A ){
sp --;
out [olen ++]=nvm_abc (2 ,ByteBuf_get_u8 (cls ,code_off +i +1 ),sp ,0 );
i +=2 ;
}
else if(op >=0x3B &&op <=0x3E ){
sp --;
out [olen ++]=nvm_abc (2 ,op -0x3B ,sp ,0 );
i +=1 ;
}
else if(op >=0x4B &&op <=0x4E ){
sp --;
out [olen ++]=nvm_abc (2 ,op -0x4B ,sp ,0 );
i +=1 ;
}
else if(op ==0x4F ){
out [olen ++]=nvm_abc (0x68 ,sp -3 ,sp -2 ,sp -1 );
sp -=3 ;
i +=1 ;
}
else if(op ==0x57 ){
sp --;
i +=1 ;
}
else if(op ==0x59 ){
out [olen ++]=nvm_abc (2 ,sp ,sp -1 ,0 );
sp ++;
i +=1 ;
}
else if(op ==0x60 ){
out [olen ++]=nvm_abc (0x10 ,sp -2 ,sp -2 ,sp -1 );
sp --;
i +=1 ;
}
else if(op ==0x64 ){
out [olen ++]=nvm_abc (0x11 ,sp -2 ,sp -2 ,sp -1 );
sp --;
i +=1 ;
}
else if(op ==0x68 ){
out [olen ++]=nvm_abc (0x12 ,sp -2 ,sp -2 ,sp -1 );
sp --;
i +=1 ;
}
else if(op ==0x6C ){
out [olen ++]=nvm_abc (0x13 ,sp -2 ,sp -2 ,sp -1 );
sp --;
i +=1 ;
}
else if(op ==0x84 ){
int64_t idx =ByteBuf_get_u8 (cls ,code_off +i +1 );
int64_t c =ByteBuf_get_u8 (cls ,code_off +i +2 );
if(c >=128 )c -=256 ;
out [olen ++]=nvm_asbx (0x14 ,idx ,c );
i +=3 ;
}
else if(op ==0xA1 ||op ==0xA3 ||op ==0x9F ||op ==0xA2 ){
int64_t rel =ByteBuf_get_i16_be (cls ,code_off +i +1 );
int64_t tgt =i +rel ;
out [olen ++]=nvm_abc ((op ==0xA3 )?0x22 :(op ==0x9F ?0x21 :0x20 ),sp -2 ,sp -2 ,sp -1 );
fix_idx [fix_cnt ]=olen ;
fix_tgt [fix_cnt ++]=tgt ;
out [olen ++]=nvm_asbx (0x31 ,sp -2 ,0 );
sp -=2 ;
if(tgt >=0 &&tgt <code_len )exp_sp [tgt ]=sp ;
i +=3 ;
}
else if(op ==0xA7 ){
int64_t rel =ByteBuf_get_i16_be (cls ,code_off +i +1 );
int64_t tgt =i +rel ;
fix_idx [fix_cnt ]=olen ;
fix_tgt [fix_cnt ++]=tgt ;
out [olen ++]=nvm_asbx (0x30 ,0 ,0 );
if(tgt >=0 &&tgt <code_len )exp_sp [tgt ]=sp ;
i +=3 ;
}
else if(op ==0xB2 ){
out [olen ++]=nvm_asbx (0x60 ,sp ++,ByteBuf_get_u16_be (cls ,code_off +i +1 ));
i +=3 ;
}
else if(op ==0xB4 ){
out [olen ++]=nvm_asbx (0x64 ,sp -1 ,ByteBuf_get_u16_be (cls ,code_off +i +1 ));
i +=3 ;
}
else if(op ==0xB5 ){
out [olen ++]=nvm_asbx (0x65 ,sp -2 ,ByteBuf_get_u16_be (cls ,code_off +i +1 ));
sp -=2 ;
i +=3 ;
}
else if(op ==0xB6 ||op ==0xB7 ||op ==0xB8 ){
int64_t cpi =ByteBuf_get_u16_be (cls ,code_off +i +1 );
char *mc ="";
char *mn ="";
char *md ="";
cp_method_info (cp ,cpi ,&mc ,&mn ,&md );
int64_t na =cp_desc_nargs (md );
int64_t pc_c =(op ==0xB8 )?na :(na +1 );
int64_t bs =sp -pc_c ;
if(bs <max_locals )bs =max_locals ;
out [olen ++]=nvm_asbx (op ==0xB8 ?0x63 :0x61 ,bs ,cpi );
sp =bs ;
if(!strstr (md ,")V"))sp ++;
i +=3 ;
}
else if(op ==0xB9 ){
int64_t cpi =ByteBuf_get_u16_be (cls ,code_off +i +1 );
char *mc ="";
char *mn ="";
char *md ="";
cp_method_info (cp ,cpi ,&mc ,&mn ,&md );
int64_t bs =sp -(cp_desc_nargs (md )+1 );
if(bs <max_locals )bs =max_locals ;
out [olen ++]=nvm_asbx (0x61 ,bs ,cpi );
sp =bs ;
if(!strstr (md ,")V"))sp ++;
i +=5 ;
}
else if(op ==0xBA ){
int64_t cpi =ByteBuf_get_u16_be (cls ,code_off +i +1 );
int64_t na =0 ;
if(cp &&cpi <cp ->count ){
int64_t nat =cp ->idx2 [cpi ];
char *md =(nat <cp ->count &&cp ->idx2 [nat ]<cp ->count &&cp ->strs [cp ->idx2 [nat ]])?cp ->strs [cp ->idx2 [nat ]]:"";
na =cp_desc_nargs (md );
}
int64_t bs =sp -na ;
if(bs <max_locals )bs =max_locals ;
out [olen ++]=nvm_asbx (0x6A ,bs ,cpi );
sp =bs +1 ;
i +=5 ;
}
else if(op ==0xBB ){
out [olen ++]=nvm_asbx (0x62 ,sp ++,ByteBuf_get_u16_be (cls ,code_off +i +1 ));
i +=3 ;
}
else if(op ==0xBC ||op ==0xBD ){
out [olen ++]=nvm_asbx (0x66 ,sp -1 ,0 );
i +=(op ==0xBC )?2 :3 ;
}
else if(op ==0xBE ){
out [olen ++]=nvm_asbx (0x69 ,sp -1 ,0 );
i +=1 ;
}
else if(op ==0xAC ||op ==0xB0 ){
sp --;
out [olen ++]=nvm_abc (0x41 ,sp ,0 ,0 );
i +=1 ;
}
else if(op ==0xB1 ){
out [olen ++]=nvm_abc (0x41 ,0 ,0 ,0 );
i +=1 ;
}
else i +=1 ;
}
for(int64_t k =0 ;
k <fix_cnt ;
k ++){
int64_t ni =fix_idx [k ];
int64_t rel =pc_map [fix_tgt [k ]]-(ni +1 );
out [ni ]=(out [ni ]&0xFFFF )|((rel &0xFFFF )<<16 );
}
free (pc_map );
free (exp_sp );
free (fix_idx );
free (fix_tgt );
NvmProgram p ={
out ,olen ,consts ,clen_k ,cp ,0 ,0 ,0 }
;
return p ;
}
int64_t nvm_run_jar(char* jar_path){
FILE *f =fopen (jar_path ,"rb");
if(!f ){
fprintf (stderr ,"error: cannot open jar %s\n",jar_path );
return 1 ;
}
fseek (f ,0 ,SEEK_END );
long sz =ftell (f );
fseek (f ,0 ,SEEK_SET );
uint8_t *raw =(uint8_t *)malloc ((size_t )sz );
fread (raw ,1 ,(size_t )sz ,f );
fclose (f );
ByteBuf jar =ByteBuf_from_raw ((int64_t )(uintptr_t )raw ,(int64_t )sz );
int64_t eocd =-1 ;
for(int64_t p =jar .len -22 ;
p >=0 &&p >=jar .len -65560 ;
p --){
if(ByteBuf_get_u32_le (&jar ,p )==(int64_t )0x06054B50 ){
eocd =p ;
break ;
}
}
int64_t cd_off =(eocd >=0 )?ByteBuf_get_u32_le (&jar ,eocd +16 ):0 ;
int64_t cd_cnt =(eocd >=0 )?ByteBuf_get_u16_le (&jar ,eocd +10 ):9999 ;
NvmJarCtx jctx ;
memset (&jctx ,0 ,sizeof (NvmJarCtx ));
int64_t main_idx =-1 ;
int64_t pos =cd_off ;
for(int64_t ei =0 ;
ei <cd_cnt ;
ei ++){
int64_t method =0 ;
int64_t comp_sz =0 ;
int64_t uncomp_sz =0 ;
int64_t data_off =0 ;
if(eocd >=0 ){
if(pos +46 >jar .len ||ByteBuf_get_u32_le (&jar ,pos )!=(int64_t )0x02014B50 )break ;
method =ByteBuf_get_u16_le (&jar ,pos +10 );
comp_sz =ByteBuf_get_u32_le (&jar ,pos +20 );
uncomp_sz =ByteBuf_get_u32_le (&jar ,pos +24 );
int64_t nlen =ByteBuf_get_u16_le (&jar ,pos +28 );
int64_t elen =ByteBuf_get_u16_le (&jar ,pos +30 );
int64_t clen_c =ByteBuf_get_u16_le (&jar ,pos +32 );
int64_t lfh =ByteBuf_get_u32_le (&jar ,pos +42 );
pos +=46 +nlen +elen +clen_c ;
if(lfh +30 >jar .len )continue ;
int64_t ln =ByteBuf_get_u16_le (&jar ,lfh +26 );
int64_t le =ByteBuf_get_u16_le (&jar ,lfh +28 );
data_off =lfh +30 +ln +le ;
}
else {
if(pos +30 >=jar .len ||ByteBuf_get_u32_le (&jar ,pos )!=(int64_t )0x04034B50 )break ;
method =ByteBuf_get_u16_le (&jar ,pos +8 );
comp_sz =ByteBuf_get_u32_le (&jar ,pos +18 );
uncomp_sz =ByteBuf_get_u32_le (&jar ,pos +22 );
int64_t nlen =ByteBuf_get_u16_le (&jar ,pos +26 );
int64_t elen =ByteBuf_get_u16_le (&jar ,pos +28 );
data_off =pos +30 +nlen +elen ;
pos =data_off +comp_sz ;
}
ByteBuf cls =ByteBuf_new (uncomp_sz +128 );
bool ok_cls =false ;
if(method ==0 &&comp_sz >4 ){
free (cls .data );
cls =ByteBuf_from_raw ((int64_t )(uintptr_t )(raw +data_off ),comp_sz );
ok_cls =true ;
}
else if(method ==8 &&comp_sz >0 &&data_off +comp_sz <=jar .len ){
ok_cls =zip_inflate (raw +data_off ,comp_sz ,&cls );
}
if(ok_cls &&cls .len >10 &&ByteBuf_get_u32_be (&cls ,0 )==(int64_t )0xCAFEBABE ){
CpPool *cp =cp_pool_new (ByteBuf_get_u16_be (&cls ,8 ));
int64_t coff =10 ;
int64_t code_ni =-1 ;
int64_t bsm_ni =-1 ;
for(int64_t idx =1 ;
idx <cp ->count ;
idx ++){
int64_t tag =ByteBuf_get_u8 (&cls ,coff ++);
cp ->tags [idx ]=tag ;
if(tag ==1 ){
int64_t sl =ByteBuf_get_u16_be (&cls ,coff );
coff +=2 ;
char *s =(char *)malloc ((size_t )sl +1 );
memcpy (s ,cls .data +coff ,(size_t )sl );
s [sl ]=0 ;
cp ->strs [idx ]=s ;
if(strcmp (s ,"Code")==0 )code_ni =idx ;
if(strcmp (s ,"BootstrapMethods")==0 )bsm_ni =idx ;
coff +=sl ;
}
else if(tag ==3 ||tag ==4 ){
cp ->ints [idx ]=ByteBuf_get_u32_be (&cls ,coff );
coff +=4 ;
}
else if(tag ==9 ||tag ==10 ||tag ==11 ||tag ==12 ||tag ==17 ||tag ==18 ){
cp ->idx1 [idx ]=ByteBuf_get_u16_be (&cls ,coff );
cp ->idx2 [idx ]=ByteBuf_get_u16_be (&cls ,coff +2 );
coff +=4 ;
}
else if(tag ==5 ||tag ==6 ){
coff +=8 ;
idx ++;
}
else if(tag ==7 ||tag ==8 ||tag ==16 ||tag ==19 ||tag ==20 ){
cp ->idx1 [idx ]=ByteBuf_get_u16_be (&cls ,coff );
coff +=2 ;
}
else if(tag ==15 )coff +=3 ;
}
int64_t this_c =ByteBuf_get_u16_be (&cls ,coff +2 );
char *cls_name =(this_c <cp ->count &&cp ->idx1 [this_c ]<cp ->count &&cp ->strs [cp ->idx1 [this_c ]])?cp ->strs [cp ->idx1 [this_c ]]:"";
coff +=6 ;
int64_t if_cnt =ByteBuf_get_u16_be (&cls ,coff );
coff +=2 +if_cnt *2 ;
int64_t fld_cnt =ByteBuf_get_u16_be (&cls ,coff );
coff +=2 ;
for(int64_t fi =0 ;
fi <fld_cnt ;
fi ++){
int64_t ac =ByteBuf_get_u16_be (&cls ,coff +6 );
coff +=8 ;
for(int64_t ai =0 ;
ai <ac ;
ai ++)coff +=6 +ByteBuf_get_u32_be (&cls ,coff +2 );
}
int64_t m_cnt =ByteBuf_get_u16_be (&cls ,coff );
coff +=2 ;
int64_t m_start =coff ;
for(int64_t mi =0 ;
mi <m_cnt ;
mi ++){
int64_t ac =ByteBuf_get_u16_be (&cls ,coff +6 );
coff +=8 ;
for(int64_t ai =0 ;
ai <ac ;
ai ++)coff +=6 +ByteBuf_get_u32_be (&cls ,coff +2 );
}
int64_t ca_cnt =ByteBuf_get_u16_be (&cls ,coff );
coff +=2 ;
for(int64_t cai =0 ;
cai <ca_cnt ;
cai ++){
int64_t an =ByteBuf_get_u16_be (&cls ,coff );
int64_t al =ByteBuf_get_u32_be (&cls ,coff +2 );
if(an ==bsm_ni ){
int64_t nb =ByteBuf_get_u16_be (&cls ,coff +6 );
int64_t bp =coff +8 ;
for(int64_t bi =0 ;
bi <nb &&bi <64 ;
bi ++){
int64_t na =ByteBuf_get_u16_be (&cls ,bp +2 );
bp +=4 ;
if(na >0 ){
int64_t a0 =ByteBuf_get_u16_be (&cls ,bp );
if(a0 <cp ->count &&cp ->tags [a0 ]==8 &&cp ->idx1 [a0 ]<cp ->count )cp ->bsm_tmpl [bi ]=cp ->strs [cp ->idx1 [a0 ]];
}
bp +=na *2 ;
cp ->bsm_cnt =bi +1 ;
}
}
coff +=6 +al ;
}
coff =m_start ;
for(int64_t mi =0 ;
mi <m_cnt ;
mi ++){
int64_t mni =ByteBuf_get_u16_be (&cls ,coff +2 );
int64_t mdi =ByteBuf_get_u16_be (&cls ,coff +4 );
int64_t ac =ByteBuf_get_u16_be (&cls ,coff +6 );
coff +=8 ;
char *mn =(mni <cp ->count &&cp ->strs [mni ])?cp ->strs [mni ]:"";
char *md =(mdi <cp ->count &&cp ->strs [mdi ])?cp ->strs [mdi ]:"";
for(int64_t ai =0 ;
ai <ac ;
ai ++){
int64_t aname =ByteBuf_get_u16_be (&cls ,coff );
int64_t alen =ByteBuf_get_u32_be (&cls ,coff +2 );
if(aname ==code_ni ){
int64_t ml =ByteBuf_get_u16_be (&cls ,coff +8 );
int64_t cl =ByteBuf_get_u32_be (&cls ,coff +10 );
NvmProgram pg =jvm_translate_code (&cls ,cp ,coff +14 ,cl ,ml );
if(strcmp (mn ,"main")==0 )main_idx =jctx .count ;
jctx_push (&jctx ,cls_name ,mn ,md ,pg );
}
coff +=6 +alen ;
}
}
}
if(method !=0 )free (cls .data );
}
if(main_idx >=0 )nvm_run_ctx (&jctx .progs [main_idx ],&jctx ,0 ,0 );
else if(jctx .count >0 )nvm_run_ctx (&jctx .progs [jctx .count -1 ],&jctx ,0 ,0 );
free (raw );
return 0 ;
}
typedef struct JprMeta JprMeta;
struct JprMeta {
    char name[64];
    char version[32];
    char author[64];
    char license[64];
    int64_t fn_count;
};
typedef struct JprEntry JprEntry;
struct JprEntry {
    char* key;
    char* op;
    bool has_bc;
    NvmProgram prog;
};
typedef struct JprTable JprTable;
struct JprTable {
    JprEntry* items;
    int64_t count;
    int64_t cap;
    JprMeta metas[64];
    int64_t meta_cnt;
    bool loaded;
};
static JprTable g_jpr ={
0 ,0 ,0 ,{
0 }
,0 ,false }
;
void jpr_register_full(char* key, char* op, int64_t* bc, int64_t bclen){
for(int64_t i =0 ;
i <g_jpr .count ;
i ++){
if(strcmp (g_jpr .items [i ].key ,key )==0 ){
free (g_jpr .items [i ].op );
g_jpr .items [i ].op =strdup (op );
g_jpr .items [i ].has_bc =(bclen >0 );
if(bclen >0 ){
NvmProgram pg ={
bc ,bclen ,0 ,0 ,0 ,0 ,0 ,0 }
;
nvm_jit_compile (&pg );
g_jpr .items [i ].prog =pg ;
}
return ;
}
}
if(g_jpr .count >=g_jpr .cap ){
g_jpr .cap =g_jpr .cap ?g_jpr .cap *2 :32 ;
g_jpr .items =(JprEntry *)realloc (g_jpr .items ,(size_t )g_jpr .cap *sizeof (JprEntry ));
}
int64_t i =g_jpr .count ++;
g_jpr .items [i ].key =strdup (key );
g_jpr .items [i ].op =strdup (op );
g_jpr .items [i ].has_bc =(bclen >0 );
if(bclen >0 ){
NvmProgram pg ={
bc ,bclen ,0 ,0 ,0 ,0 ,0 ,0 }
;
nvm_jit_compile (&pg );
g_jpr .items [i ].prog =pg ;
}
else {
memset (&g_jpr .items [i ].prog ,0 ,sizeof (NvmProgram ));
}
}
int64_t jpr_load_file(char* path){
FILE *f =fopen (path ,"rb");
if(!f )return 0 ;
char line [2048 ];
char cur_key [256 ]={
0 }
;
char cur_op [512 ]={
0 }
;
int64_t *bc =0 ;
int64_t bclen =0 ;
int64_t bccap =0 ;
int64_t loaded =0 ;
int64_t mi =(g_jpr .meta_cnt <64 )?g_jpr .meta_cnt ++:63 ;
memset (&g_jpr .metas [mi ],0 ,sizeof (JprMeta ));
snprintf (g_jpr .metas [mi ].name ,64 ,"%s",path );
snprintf (g_jpr .metas [mi ].version ,32 ,"1.0");
snprintf (g_jpr .metas [mi ].license ,64 ,"LGPL-3.0-only");
while(fgets (line ,sizeof (line ),f )){
line [strcspn (line ,"\r\n")]=0 ;
char *p =line ;
while(*p ==32 ||*p ==9 )p ++;
if(p [0 ]==0 ||(p [0 ]==47 &&p [1 ]==47 ))continue ;
if(strncmp (p ,"@plugin ",8 )==0 )snprintf (g_jpr .metas [mi ].name ,64 ,"%s",p +8 );
else if(strncmp (p ,"@version ",9 )==0 )snprintf (g_jpr .metas [mi ].version ,32 ,"%s",p +9 );
else if(strncmp (p ,"@author ",8 )==0 )snprintf (g_jpr .metas [mi ].author ,64 ,"%s",p +8 );
else if(strncmp (p ,"@license ",9 )==0 )snprintf (g_jpr .metas [mi ].license ,64 ,"%s",p +9 );
else if(strncmp (p ,"@jpr ",5 )==0 ){
snprintf (cur_key ,sizeof (cur_key ),"%s",p +5 );
char *sp =strchr (cur_key ,32 );
if(sp )*sp =0 ;
cur_op [0 ]=0 ;
bc =0 ;
bclen =0 ;
bccap =0 ;
}
else if(strncmp (p ,"@bc ",4 )==0 &&cur_key [0 ]!=0 ){
char *q =p +4 ;
while(*q ){
while(*q ==32 ||*q ==9 )q ++;
if(*q ==0 )break ;
int64_t ins =(int64_t )strtoll (q ,&q ,16 );
if(bclen >=bccap ){
bccap =bccap ?bccap *2 :32 ;
bc =(int64_t *)realloc (bc ,(size_t )bccap *sizeof (int64_t ));
}
bc [bclen ++]=ins ;
}
}
else if(strncmp (p ,"@end",4 )==0 &&cur_key [0 ]!=0 ){
jpr_register_full (cur_key ,cur_op [0 ]?cur_op :"bc",bc ,bclen );
cur_key [0 ]=0 ;
g_jpr .metas [mi ].fn_count ++;
loaded ++;
}
else if(cur_key [0 ]!=0 ){
snprintf (cur_op ,sizeof (cur_op ),"%s",p );
}
}
fclose (f );
return loaded ;
}
void jpr_load_dir(char* dir_path){
if(g_jpr .loaded )return ;
g_jpr .loaded =true ;
DIR *d =opendir (dir_path );
if(!d )return ;
struct dirent *e ;
while((e =readdir (d ))!=0 ){
size_t l =strlen (e ->d_name );
if(l >4 &&strcmp (e ->d_name +l -4 ,".sdp")==0 ){
char fp [512 ];
snprintf (fp ,sizeof (fp ),"%s/%s",dir_path ,e ->d_name );
jpr_load_file (fp );
}
}
closedir (d );
}
void jpr_list_plugins(void){
jpr_load_dir ("plugins");
printf ("Loaded .sdp plugins (%lld):\n",(long long )g_jpr .meta_cnt );
for(int64_t i =0 ;
i <g_jpr .meta_cnt ;
i ++){
printf ("  - %s v%s [%s] (%lld methods)\n",g_jpr .metas [i ].name ,g_jpr .metas [i ].version ,g_jpr .metas [i ].license ,(long long )g_jpr .metas [i ].fn_count );
}
}
bool jpr_try_invoke(char* cls, char* meth, int64_t* regs, int64_t base, int64_t arg0, Arena* heap){
jpr_load_dir ("plugins");
char key [256 ];
snprintf (key ,sizeof (key ),"%s.%s",cls ,meth );
for(int64_t i =0 ;
i <g_jpr .count ;
i ++){
if(strcmp (g_jpr .items [i ].key ,key )==0 ){
if(g_jpr .items [i ].has_bc ){
regs [base ]=nvm_run_ctx (&g_jpr .items [i ].prog ,0 ,&regs [arg0 ],4 );
return true ;
}
char *op =g_jpr .items [i ].op ;
int64_t a =regs [arg0 ];
int64_t b =regs [arg0 +1 ];
int64_t c =regs [arg0 +2 ];
if(strncmp (op ,"clamp(",6 )==0 ){
regs [base ]=(a <b )?b :((a >c )?c :a );
return true ;
}
if(strncmp (op ,"signum(",7 )==0 ){
regs [base ]=(a >0 )?1 :((a <0 )?-1 :0 );
return true ;
}
if(strncmp (op ,"abs(",4 )==0 ){
regs [base ]=(a <0 )?-a :a ;
return true ;
}
if(strncmp (op ,"min(",4 )==0 ){
regs [base ]=(a <b )?a :b ;
return true ;
}
if(strncmp (op ,"max(",4 )==0 ){
regs [base ]=(a >b )?a :b ;
return true ;
}
if(strncmp (op ,"add(",4 )==0 ){
regs [base ]=a +b ;
return true ;
}
if(strncmp (op ,"sub(",4 )==0 ){
regs [base ]=a -b ;
return true ;
}
if(strncmp (op ,"mul(",4 )==0 ){
regs [base ]=(strstr (op ,"arg0, arg0")!=0 )?(a *a ):(a *b );
return true ;
}
if(strncmp (op ,"div(",4 )==0 ){
regs [base ]=b ?(a /b ):0 ;
return true ;
}
if(strncmp (op ,"mod(",4 )==0 ){
regs [base ]=b ?(a %b ):0 ;
return true ;
}
if(strncmp (op ,"parse_int(",10 )==0 ){
char *s =(char *)(uintptr_t )a ;
regs [base ]=s ?(int64_t )strtoll (s ,0 ,10 ):0 ;
return true ;
}
if(strncmp (op ,"now_ms(",7 )==0 ){
regs [base ]=time_now_ms ();
return true ;
}
if(strncmp (op ,"str_len(",8 )==0 ){
char *s =(char *)(uintptr_t )a ;
regs [base ]=s ?(int64_t )strlen (s ):0 ;
return true ;
}
if(strncmp (op ,"str_eq(",7 )==0 ){
char *s1 =(char *)(uintptr_t )a ;
char *s2 =(char *)(uintptr_t )b ;
regs [base ]=(s1 &&s2 &&strcmp (s1 ,s2 )==0 )?1 :0 ;
return true ;
}
if(strncmp (op ,"str_contains(",13 )==0 ){
char *s1 =(char *)(uintptr_t )a ;
char *s2 =(char *)(uintptr_t )b ;
regs [base ]=(s1 &&s2 &&strstr (s1 ,s2 )!=0 )?1 :0 ;
return true ;
}
if(strncmp (op ,"str_upper(",10 )==0 ||strncmp (op ,"str_lower(",10 )==0 ){
char *s =(char *)(uintptr_t )a ;
if(!s ){
regs [base ]=0 ;
return true ;
}
int64_t l =(int64_t )strlen (s );
char *out =(char *)(uintptr_t )Arena_alloc (heap ,l +1 );
for(int64_t k =0 ;
k <l ;
k ++)out [k ]=(strncmp (op ,"str_upper(",10 )==0 )?(char )toupper ((unsigned char )s [k ]):(char )tolower ((unsigned char )s [k ]);
out [l ]=0 ;
regs [base ]=(int64_t )(uintptr_t )out ;
return true ;
}
if(strncmp (op ,"str_trim(",9 )==0 ){
char *s =(char *)(uintptr_t )a ;
if(!s ){
regs [base ]=0 ;
return true ;
}
while(*s ==32 ||*s ==9 ||*s ==10 ||*s ==13 )s ++;
int64_t l =(int64_t )strlen (s );
while(l >0 &&(s [l -1 ]==32 ||s [l -1 ]==9 ||s [l -1 ]==10 ||s [l -1 ]==13 ))l --;
char *out =(char *)(uintptr_t )Arena_alloc (heap ,l +1 );
memcpy (out ,s ,(size_t )l );
out [l ]=0 ;
regs [base ]=(int64_t )(uintptr_t )out ;
return true ;
}
if(strncmp (op ,"const_int(",10 )==0 ){
regs [base ]=(int64_t )strtoll (op +10 ,0 ,10 );
return true ;
}
}
}
return false ;
}
int64_t nvm_jar2jpr(char* jar_path, char* out_jpr){
FILE *f =fopen (jar_path ,"rb");
if(!f ){
fprintf (stderr ,"error: cannot open jar %s\n",jar_path );
return 1 ;
}
fseek (f ,0 ,SEEK_END );
long sz =ftell (f );
fseek (f ,0 ,SEEK_SET );
uint8_t *raw =(uint8_t *)malloc ((size_t )sz );
fread (raw ,1 ,(size_t )sz ,f );
fclose (f );
ByteBuf jar =ByteBuf_from_raw ((int64_t )(uintptr_t )raw ,(int64_t )sz );
FILE *out =fopen (out_jpr ,"wb");
if(!out ){
free (raw );
return 1 ;
}
fprintf (out ,"// Generated by sodiumplus 1.0 jar2jpr from %s\n",jar_path );
fprintf (out ,"// License: LGPL-3.0-only (apps using this plugin may remain proprietary)\n");
fprintf (out ,"@plugin %s\n@version 1.0\n@license LGPL-3.0-only\n\n",jar_path );
int64_t eocd =-1 ;
for(int64_t p =jar .len -22 ;
p >=0 &&p >=jar .len -65560 ;
p --){
if(ByteBuf_get_u32_le (&jar ,p )==(int64_t )0x06054B50 ){
eocd =p ;
break ;
}
}
int64_t cd_off =(eocd >=0 )?ByteBuf_get_u32_le (&jar ,eocd +16 ):0 ;
int64_t cd_cnt =(eocd >=0 )?ByteBuf_get_u16_le (&jar ,eocd +10 ):9999 ;
int64_t pos =cd_off ;
int64_t classes =0 ;
int64_t methods =0 ;
for(int64_t ei =0 ;
ei <cd_cnt ;
ei ++){
int64_t method =0 ;
int64_t comp_sz =0 ;
int64_t uncomp_sz =0 ;
int64_t data_off =0 ;
if(eocd >=0 ){
if(pos +46 >jar .len ||ByteBuf_get_u32_le (&jar ,pos )!=(int64_t )0x02014B50 )break ;
method =ByteBuf_get_u16_le (&jar ,pos +10 );
comp_sz =ByteBuf_get_u32_le (&jar ,pos +20 );
uncomp_sz =ByteBuf_get_u32_le (&jar ,pos +24 );
int64_t nlen =ByteBuf_get_u16_le (&jar ,pos +28 );
int64_t elen =ByteBuf_get_u16_le (&jar ,pos +30 );
int64_t clen_c =ByteBuf_get_u16_le (&jar ,pos +32 );
int64_t lfh =ByteBuf_get_u32_le (&jar ,pos +42 );
pos +=46 +nlen +elen +clen_c ;
if(lfh +30 >jar .len )continue ;
data_off =lfh +30 +ByteBuf_get_u16_le (&jar ,lfh +26 )+ByteBuf_get_u16_le (&jar ,lfh +28 );
}
else {
if(pos +30 >=jar .len ||ByteBuf_get_u32_le (&jar ,pos )!=(int64_t )0x04034B50 )break ;
method =ByteBuf_get_u16_le (&jar ,pos +8 );
comp_sz =ByteBuf_get_u32_le (&jar ,pos +18 );
uncomp_sz =ByteBuf_get_u32_le (&jar ,pos +22 );
data_off =pos +30 +ByteBuf_get_u16_le (&jar ,pos +26 )+ByteBuf_get_u16_le (&jar ,pos +28 );
pos =data_off +comp_sz ;
}
ByteBuf cls =ByteBuf_new (uncomp_sz +128 );
bool ok_c =false ;
if(method ==0 &&comp_sz >4 ){
free (cls .data );
cls =ByteBuf_from_raw ((int64_t )(uintptr_t )(raw +data_off ),comp_sz );
ok_c =true ;
}
else if(method ==8 &&comp_sz >0 &&data_off +comp_sz <=jar .len )ok_c =zip_inflate (raw +data_off ,comp_sz ,&cls );
if(ok_c &&cls .len >10 &&ByteBuf_get_u32_be (&cls ,0 )==(int64_t )0xCAFEBABE ){
classes ++;
CpPool *cp =cp_pool_new (ByteBuf_get_u16_be (&cls ,8 ));
int64_t coff =10 ;
int64_t code_ni =-1 ;
for(int64_t idx =1 ;
idx <cp ->count ;
idx ++){
int64_t tag =ByteBuf_get_u8 (&cls ,coff ++);
cp ->tags [idx ]=tag ;
if(tag ==1 ){
int64_t sl =ByteBuf_get_u16_be (&cls ,coff );
coff +=2 ;
char *s =(char *)malloc ((size_t )sl +1 );
memcpy (s ,cls .data +coff ,(size_t )sl );
s [sl ]=0 ;
cp ->strs [idx ]=s ;
if(strcmp (s ,"Code")==0 )code_ni =idx ;
coff +=sl ;
}
else if(tag ==3 ||tag ==4 ){
cp ->ints [idx ]=ByteBuf_get_u32_be (&cls ,coff );
coff +=4 ;
}
else if(tag ==9 ||tag ==10 ||tag ==11 ||tag ==12 ||tag ==17 ||tag ==18 ){
cp ->idx1 [idx ]=ByteBuf_get_u16_be (&cls ,coff );
cp ->idx2 [idx ]=ByteBuf_get_u16_be (&cls ,coff +2 );
coff +=4 ;
}
else if(tag ==5 ||tag ==6 ){
coff +=8 ;
idx ++;
}
else if(tag ==7 ||tag ==8 ||tag ==16 ||tag ==19 ||tag ==20 ){
cp ->idx1 [idx ]=ByteBuf_get_u16_be (&cls ,coff );
coff +=2 ;
}
else if(tag ==15 )coff +=3 ;
}
int64_t tc =ByteBuf_get_u16_be (&cls ,coff +2 );
int64_t sc =ByteBuf_get_u16_be (&cls ,coff +4 );
char *cn =(tc <cp ->count &&cp ->idx1 [tc ]<cp ->count &&cp ->strs [cp ->idx1 [tc ]])?cp ->strs [cp ->idx1 [tc ]]:"Unknown";
char *sn =(sc >0 &&sc <cp ->count &&cp ->idx1 [sc ]<cp ->count &&cp ->strs [cp ->idx1 [sc ]])?cp ->strs [cp ->idx1 [sc ]]:"java/lang/Object";
fprintf (out ,"// class %s extends %s (cp=%lld)\n",cn ,sn ,(long long )cp ->count );
coff +=6 ;
coff +=2 +ByteBuf_get_u16_be (&cls ,coff )*2 ;
int64_t fc =ByteBuf_get_u16_be (&cls ,coff );
coff +=2 ;
for(int64_t fi =0 ;
fi <fc ;
fi ++){
int64_t fni =ByteBuf_get_u16_be (&cls ,coff +2 );
int64_t fdi =ByteBuf_get_u16_be (&cls ,coff +4 );
fprintf (out ,"// field %s %s\n",(fni <cp ->count &&cp ->strs [fni ])?cp ->strs [fni ]:"",(fdi <cp ->count &&cp ->strs [fdi ])?cp ->strs [fdi ]:"");
int64_t ac =ByteBuf_get_u16_be (&cls ,coff +6 );
coff +=8 ;
for(int64_t ai =0 ;
ai <ac ;
ai ++)coff +=6 +ByteBuf_get_u32_be (&cls ,coff +2 );
}
int64_t mc =ByteBuf_get_u16_be (&cls ,coff );
coff +=2 ;
for(int64_t mi =0 ;
mi <mc ;
mi ++){
int64_t mni =ByteBuf_get_u16_be (&cls ,coff +2 );
int64_t mdi =ByteBuf_get_u16_be (&cls ,coff +4 );
char *mn =(mni <cp ->count &&cp ->strs [mni ])?cp ->strs [mni ]:"";
char *md =(mdi <cp ->count &&cp ->strs [mdi ])?cp ->strs [mdi ]:"";
int64_t ac =ByteBuf_get_u16_be (&cls ,coff +6 );
coff +=8 ;
for(int64_t ai =0 ;
ai <ac ;
ai ++){
int64_t an =ByteBuf_get_u16_be (&cls ,coff );
int64_t al =ByteBuf_get_u32_be (&cls ,coff +2 );
if(an ==code_ni ){
int64_t ml =ByteBuf_get_u16_be (&cls ,coff +8 );
int64_t cl =ByteBuf_get_u32_be (&cls ,coff +10 );
NvmProgram pg =jvm_translate_code (&cls ,cp ,coff +14 ,cl ,ml );
fprintf (out ,"@jpr %s.%s %s\n@bc",cn ,mn ,md );
for(int64_t k =0 ;
k <pg .code_len ;
k ++)fprintf (out ," %08x",(unsigned int )(pg .code [k ]&(int64_t )0xFFFFFFFF ));
fprintf (out ,"\n@end\n\n");
free (pg .code );
free (pg .consts );
methods ++;
}
coff +=6 +al ;
}
}
cp_pool_free (cp );
}
if(method !=0 )free (cls .data );
}
fclose (out );
free (raw );
printf ("[jar2jpr] converted %lld classes, %lld methods -> %s\n",(long long )classes ,(long long )methods ,out_jpr );
return 0 ;
}
void pe_pad_str(ByteBuf* b, char* s, int64_t total){
int64_t l =(int64_t )strlen (s );
for(int64_t i =0 ;
i <total ;
i ++)ByteBuf_u8 (b ,(i <l )?(int64_t )s [i ]:0 );
}
bool emit_pe64_from_code(ByteBuf* code, int64_t* iat_off, int64_t* iat_slot, int64_t iat_cnt, char* out_path){
int64_t text_raw_sz =((code ->len +511 )/512 )*512 ;
if(text_raw_sz <512 )text_raw_sz =512 ;
int64_t idata_rva =0x1000 +(((text_raw_sz +4095 )/4096 )*4096 );
int64_t iat_rva =idata_rva +88 ;
for(int64_t k =0 ;
k <iat_cnt ;
k ++){
int64_t poff =iat_off [k ];
ByteBuf_patch_u32_le (code ,poff ,(iat_rva +iat_slot [k ]*8 )-(0x1000 +poff +4 ));
}
ByteBuf pe =ByteBuf_new (1024 +text_raw_sz +512 );
ByteBuf_u8 (&pe ,'M' );
ByteBuf_u8 (&pe ,'Z' );
for(int64_t i =2 ;
i <60 ;
i ++)ByteBuf_u8 (&pe ,0 );
ByteBuf_u32_le (&pe ,64 );
ByteBuf_u32_le (&pe ,0x00004550 );
ByteBuf_u16_le (&pe ,0x8664 );
ByteBuf_u16_le (&pe ,2 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u16_le (&pe ,240 );
ByteBuf_u16_le (&pe ,0x0022 );
ByteBuf_u16_le (&pe ,0x020B );
ByteBuf_u8 (&pe ,1 );
ByteBuf_u8 (&pe ,0 );
ByteBuf_u32_le (&pe ,text_raw_sz );
ByteBuf_u32_le (&pe ,512 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,0x1000 );
ByteBuf_u32_le (&pe ,0x1000 );
ByteBuf_u32_le (&pe ,0x40000000 );
ByteBuf_u32_le (&pe ,1 );
ByteBuf_u32_le (&pe ,0x1000 );
ByteBuf_u32_le (&pe ,0x200 );
ByteBuf_u16_le (&pe ,6 );
ByteBuf_u16_le (&pe ,0 );
ByteBuf_u16_le (&pe ,0 );
ByteBuf_u16_le (&pe ,0 );
ByteBuf_u16_le (&pe ,6 );
ByteBuf_u16_le (&pe ,0 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,idata_rva +0x1000 );
ByteBuf_u32_le (&pe ,0x200 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u16_le (&pe ,3 );
ByteBuf_u16_le (&pe ,0x8160 );
ByteBuf_u64_le (&pe ,0x100000 );
ByteBuf_u64_le (&pe ,0x1000 );
ByteBuf_u64_le (&pe ,0x100000 );
ByteBuf_u64_le (&pe ,0x1000 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,16 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,idata_rva );
ByteBuf_u32_le (&pe ,40 );
for(int64_t i =2 ;
i <16 ;
i ++){
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,0 );
}
pe_pad_str (&pe ,".text",8 );
ByteBuf_u32_le (&pe ,code ->len );
ByteBuf_u32_le (&pe ,0x1000 );
ByteBuf_u32_le (&pe ,text_raw_sz );
ByteBuf_u32_le (&pe ,0x200 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u16_le (&pe ,0 );
ByteBuf_u16_le (&pe ,0 );
ByteBuf_u32_le (&pe ,0x60000020 );
pe_pad_str (&pe ,".idata",8 );
ByteBuf_u32_le (&pe ,226 );
ByteBuf_u32_le (&pe ,idata_rva );
ByteBuf_u32_le (&pe ,512 );
ByteBuf_u32_le (&pe ,0x200 +text_raw_sz );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u16_le (&pe ,0 );
ByteBuf_u16_le (&pe ,0 );
ByteBuf_u32_le (&pe ,(int64_t )0xC0000040 );
while(pe .len <0x200 )ByteBuf_u8 (&pe ,0 );
for(int64_t i =0 ;
i <code ->len ;
i ++)ByteBuf_u8 (&pe ,code ->data [i ]);
while(pe .len <0x200 +text_raw_sz )ByteBuf_u8 (&pe ,0 );
ByteBuf_u32_le (&pe ,idata_rva +40 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,0 );
ByteBuf_u32_le (&pe ,idata_rva +136 );
ByteBuf_u32_le (&pe ,idata_rva +88 );
for(int64_t i =0 ;
i <5 ;
i ++)ByteBuf_u32_le (&pe ,0 );
for(int64_t r =0 ;
r <2 ;
r ++){
ByteBuf_u64_le (&pe ,idata_rva +150 );
ByteBuf_u64_le (&pe ,idata_rva +164 );
ByteBuf_u64_le (&pe ,idata_rva +180 );
ByteBuf_u64_le (&pe ,idata_rva +192 );
ByteBuf_u64_le (&pe ,idata_rva +208 );
ByteBuf_u64_le (&pe ,0 );
}
pe_pad_str (&pe ,"kernel32.dll",14 );
ByteBuf_u16_le (&pe ,0 );
pe_pad_str (&pe ,"ExitProcess",12 );
ByteBuf_u16_le (&pe ,0 );
pe_pad_str (&pe ,"GetStdHandle",14 );
ByteBuf_u16_le (&pe ,0 );
pe_pad_str (&pe ,"WriteFile",10 );
ByteBuf_u16_le (&pe ,0 );
pe_pad_str (&pe ,"VirtualAlloc",14 );
ByteBuf_u16_le (&pe ,0 );
pe_pad_str (&pe ,"GetTickCount64",16 );
while(pe .len <0x200 +text_raw_sz +512 )ByteBuf_u8 (&pe ,0 );
bool ok_w =ByteBuf_write_exec (&pe ,out_path );
free (pe .data );
return ok_w ;
}
bool win64_compile_file(char* src_path, char* out_exe){
ByteBuf code ;
int64_t iat_off [128 ];
int64_t iat_slot [128 ];
int64_t iat_cnt =0 ;
if(!native_compile_ex (src_path ,out_exe ,"x64",true ,&code ,iat_off ,iat_slot ,&iat_cnt ))return false ;
bool res =emit_pe64_from_code (&code ,iat_off ,iat_slot ,iat_cnt ,out_exe );
free (code .data );
return res ;
}
int64_t zip_crc32(uint8_t* data, int64_t len){
uint32_t crc =(uint32_t )0xFFFFFFFF ;
for(int64_t i =0 ;
i <len ;
i ++){
crc ^=(uint32_t )data [i ];
for(int64_t b =0 ;
b <8 ;
b ++)crc =(crc &1 )?((crc >>1 )^(uint32_t )0xEDB88320 ):(crc >>1 );
}
return (int64_t )(~crc );
}
void axml_str(ByteBuf* b, char* s){
int64_t l =(int64_t )strlen (s );
ByteBuf_u16_le (b ,l );
for(int64_t i =0 ;
i <l ;
i ++)ByteBuf_u16_le (b ,(int64_t )s [i ]);
ByteBuf_u16_le (b ,0 );
}
void axml_hdr(ByteBuf* b, int64_t typ, int64_t hsz, int64_t sz){
ByteBuf_u16_le (b ,typ );
ByteBuf_u16_le (b ,hsz );
ByteBuf_u32_le (b ,sz );
}
ByteBuf build_min_axml_manifest(char* pkg){
ByteBuf pool =ByteBuf_new (1024 );
ByteBuf sdata =ByteBuf_new (1024 );
int64_t offs [10 ];
char *strs [10 ];
strs [0 ]="hasCode";
strs [1 ]="name";
strs [2 ]="value";
strs [3 ]="http://schemas.android.com/apk/res/android";
strs [4 ]="android";
strs [5 ]="manifest";
strs [6 ]="package";
strs [7 ]=pkg ;
strs [8 ]="application";
strs [9 ]="activity";
for(int64_t i =0 ;
i <10 ;
i ++){
offs [i ]=sdata .len ;
axml_str (&sdata ,strs [i ]);
}
while((sdata .len &3 )!=0 )ByteBuf_u8 (&sdata ,0 );
axml_hdr (&pool ,0x0001 ,28 ,68 +sdata .len );
ByteBuf_u32_le (&pool ,10 );
ByteBuf_u32_le (&pool ,0 );
ByteBuf_u32_le (&pool ,0 );
ByteBuf_u32_le (&pool ,68 );
ByteBuf_u32_le (&pool ,0 );
for(int64_t i =0 ;
i <10 ;
i ++)ByteBuf_u32_le (&pool ,offs [i ]);
for(int64_t i =0 ;
i <sdata .len ;
i ++)ByteBuf_u8 (&pool ,sdata .data [i ]);
ByteBuf rmap =ByteBuf_new (64 );
axml_hdr (&rmap ,0x0180 ,8 ,20 );
ByteBuf_u32_le (&rmap ,0x0101000C );
ByteBuf_u32_le (&rmap ,0x01010003 );
ByteBuf_u32_le (&rmap ,0x01010024 );
ByteBuf nd =ByteBuf_new (512 );
axml_hdr (&nd ,0x0100 ,16 ,24 );
ByteBuf_u32_le (&nd ,1 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,4 );
ByteBuf_u32_le (&nd ,3 );
axml_hdr (&nd ,0x0102 ,16 ,56 );
ByteBuf_u32_le (&nd ,2 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,5 );
ByteBuf_u16_le (&nd ,20 );
ByteBuf_u16_le (&nd ,20 );
ByteBuf_u16_le (&nd ,1 );
ByteBuf_u16_le (&nd ,0 );
ByteBuf_u16_le (&nd ,0 );
ByteBuf_u16_le (&nd ,0 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,6 );
ByteBuf_u32_le (&nd ,7 );
ByteBuf_u32_le (&nd ,0x03000008 );
ByteBuf_u32_le (&nd ,7 );
axml_hdr (&nd ,0x0102 ,16 ,56 );
ByteBuf_u32_le (&nd ,3 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,8 );
ByteBuf_u16_le (&nd ,20 );
ByteBuf_u16_le (&nd ,20 );
ByteBuf_u16_le (&nd ,1 );
ByteBuf_u16_le (&nd ,0 );
ByteBuf_u16_le (&nd ,0 );
ByteBuf_u16_le (&nd ,0 );
ByteBuf_u32_le (&nd ,3 );
ByteBuf_u32_le (&nd ,0 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,0x12000008 );
ByteBuf_u32_le (&nd ,0 );
axml_hdr (&nd ,0x0103 ,16 ,24 );
ByteBuf_u32_le (&nd ,3 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,8 );
axml_hdr (&nd ,0x0103 ,16 ,24 );
ByteBuf_u32_le (&nd ,4 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,5 );
axml_hdr (&nd ,0x0101 ,16 ,24 );
ByteBuf_u32_le (&nd ,5 );
ByteBuf_u32_le (&nd ,-1 );
ByteBuf_u32_le (&nd ,4 );
ByteBuf_u32_le (&nd ,3 );
int64_t tot =8 +pool .len +rmap .len +nd .len ;
ByteBuf axml =ByteBuf_new (tot );
axml_hdr (&axml ,0x0003 ,8 ,tot );
for(int64_t i =0 ;
i <pool .len ;
i ++)ByteBuf_u8 (&axml ,pool .data [i ]);
for(int64_t i =0 ;
i <rmap .len ;
i ++)ByteBuf_u8 (&axml ,rmap .data [i ]);
for(int64_t i =0 ;
i <nd .len ;
i ++)ByteBuf_u8 (&axml ,nd .data [i ]);
free (sdata .data );
free (pool .data );
free (rmap .data );
free (nd .data );
return axml ;
}
bool emit_android_apk(char* src_path, char* out_apk){
char *tmp_so ="/tmp/.sdp_libmain.so";
const char *pfx =getenv ("PREFIX");
char pbuf [256 ];
if(pfx ){
snprintf (pbuf ,256 ,"%s/tmp/.sdp_libmain.so",pfx );
tmp_so =pbuf ;
}
if(!native_compile_file (src_path ,tmp_so ,"arm64"))return false ;
FILE *sf =fopen (tmp_so ,"rb");
if(!sf )return false ;
fseek (sf ,0 ,SEEK_END );
long ssz =ftell (sf );
fseek (sf ,0 ,SEEK_SET );
uint8_t *sbytes =(uint8_t *)malloc ((size_t )ssz );
fread (sbytes ,1 ,(size_t )ssz ,sf );
fclose (sf );
remove (tmp_so );
ByteBuf axml =build_min_axml_manifest ("com.javapp.nativeapp");
ByteBuf apk =ByteBuf_new ((int64_t )ssz +axml .len +1024 );
char *names [2 ];
names [0 ]="AndroidManifest.xml";
names [1 ]="lib/arm64-v8a/libjppmain.so";
uint8_t *ptrs [2 ];
ptrs [0 ]=axml .data ;
ptrs [1 ]=sbytes ;
int64_t lens [2 ];
lens [0 ]=axml .len ;
lens [1 ]=(int64_t )ssz ;
int64_t crcs [2 ];
int64_t lfh_offs [2 ];
for(int64_t i =0 ;
i <2 ;
i ++){
crcs [i ]=zip_crc32 (ptrs [i ],lens [i ]);
lfh_offs [i ]=apk .len ;
int64_t nlen =(int64_t )strlen (names [i ]);
int64_t pad4 =(4 -((apk .len +30 +nlen )%4 ))%4 ;
ByteBuf_u32_le (&apk ,0x04034B50 );
ByteBuf_u16_le (&apk ,20 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u32_le (&apk ,crcs [i ]);
ByteBuf_u32_le (&apk ,lens [i ]);
ByteBuf_u32_le (&apk ,lens [i ]);
ByteBuf_u16_le (&apk ,nlen );
ByteBuf_u16_le (&apk ,pad4 );
for(int64_t k =0 ;
k <nlen ;
k ++)ByteBuf_u8 (&apk ,names [i ][k ]);
for(int64_t k =0 ;
k <pad4 ;
k ++)ByteBuf_u8 (&apk ,0 );
for(int64_t k =0 ;
k <lens [i ];
k ++)ByteBuf_u8 (&apk ,ptrs [i ][k ]);
}
int64_t cd_off =apk .len ;
for(int64_t i =0 ;
i <2 ;
i ++){
int64_t nlen =(int64_t )strlen (names [i ]);
ByteBuf_u32_le (&apk ,0x02014B50 );
ByteBuf_u16_le (&apk ,20 );
ByteBuf_u16_le (&apk ,20 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u32_le (&apk ,crcs [i ]);
ByteBuf_u32_le (&apk ,lens [i ]);
ByteBuf_u32_le (&apk ,lens [i ]);
ByteBuf_u16_le (&apk ,nlen );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u32_le (&apk ,0 );
ByteBuf_u32_le (&apk ,lfh_offs [i ]);
for(int64_t k =0 ;
k <nlen ;
k ++)ByteBuf_u8 (&apk ,names [i ][k ]);
}
int64_t cd_sz =apk .len -cd_off ;
ByteBuf_u32_le (&apk ,0x06054B50 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,0 );
ByteBuf_u16_le (&apk ,2 );
ByteBuf_u16_le (&apk ,2 );
ByteBuf_u32_le (&apk ,cd_sz );
ByteBuf_u32_le (&apk ,cd_off );
ByteBuf_u16_le (&apk ,0 );
bool ok_w =ByteBuf_write_exec (&apk ,out_apk );
free (sbytes );
free (axml .data );
free (apk .data );
if(!ok_w )return false ;
if(system ("command -v apksigner >/dev/null 2>&1")==0 ){
char scmd [1024 ];
snprintf (scmd ,1024 ,"KS=\"$HOME/.sdp_debug.jks\"; if [ ! -f \"$KS\" ] && command -v keytool >/dev/null 2>&1; then keytool -genkey -v -keystore \"$KS\" -storepass android -alias sodiumplus -keypass android -keyalg RSA -keysize 2048 -validity 10000 -dname \"CN=JavaPP,O=AndroidHyper,C=IQ\" >/dev/null 2>&1; fi; if [ -f \"$KS\" ]; then apksigner sign --ks \"$KS\" --ks-pass pass:android --key-pass pass:android \"%s\" && echo \"[apk] signed v1/v2 with $KS\"; fi",out_apk );
system (scmd );
}
else {
printf ("[apk] zipaligned unsigned .apk ready. To sign on Termux: pkg install -y apksigner openjdk-17\n");
}
return true ;
}
#include <termios.h>
typedef enum {
TK_EOF,
TK_IDENT,
TK_INT,
TK_FLOAT,
TK_STRING,
TK_PREPROC,
TK_FN,
TK_LET,
TK_MUT,
TK_STRUCT,
TK_IMPL,
TK_ENUM,
TK_IF,
TK_ELSE,
TK_FOR,
TK_IN,
TK_WHILE,
TK_RETURN,
TK_MATCH,
TK_DEFER,
TK_TEST,
TK_BENCH,
TK_IMPORT,
TK_SAY,
TK_TRUE,
TK_FALSE,
TK_SELF,
TK_LPAREN,
TK_RPAREN,
TK_LBRACE,
TK_RBRACE,
TK_LBRACK,
TK_RBRACK,
TK_COLON,
TK_SEMI,
TK_COMMA,
TK_DOT,
TK_DOTDOT,
TK_ARROW,
TK_FATARROW,
TK_PIPE,
TK_QMARK,
TK_OP
} TokenKind;
typedef struct Token Token;
struct Token {
    TokenKind kind;
    char lexeme[512];
    int64_t line;
    int64_t col;
};
typedef struct Lexer Lexer;
struct Lexer {
    char* src;
    size_t pos;
    int64_t line;
    int64_t col;
};
void Lexer_init(Lexer *self, char* source){
self->src=source ;
self->pos=0 ;
self->line=1 ;
self->col=1 ;
}
Token Lexer_next(Lexer *self){
Token t ;
memset (&t ,0 ,sizeof (Token ));
while(self->src[self->pos]){
char c =self->src[self->pos];
if(c ==' ' ||c =='\t' ||c =='\r' ){
self->pos++;
self->col++;
continue ;
}
if(c =='\n' ){
self->pos++;
self->line++;
self->col=1 ;
continue ;
}
if(c =='/' &&self->src[self->pos+1 ]=='/' ){
while(self->src[self->pos]&&self->src[self->pos]!='\n' )self->pos++;
continue ;
}
break ;
}
t .line =self->line;
t .col =self->col;
char c =self->src[self->pos];
if(!c ){
t .kind =TK_EOF ;
return t ;
}
if(c =='#' &&self->col==1 ){
size_t n =0 ;
while(self->src[self->pos]&&self->src[self->pos]!='\n' &&n <510 ){
if(self->src[self->pos]=='\\' &&self->src[self->pos+1 ]=='\n' ){
t .lexeme [n ++]=self->src[self->pos++];
t .lexeme [n ++]=self->src[self->pos++];
self->line++;
self->col=1 ;
continue ;
}
t .lexeme [n ++]=self->src[self->pos++];
self->col++;
}
t .lexeme [n ]='\0' ;
t .kind =TK_PREPROC ;
return t ;
}
if(c =='\'' ){
int start =(int )self->pos;
self->pos++;
self->col++;
if(self->src[self->pos]=='\\' ){
self->pos+=2 ;
self->col+=2 ;
}
else {
self->pos++;
self->col++;
}
if(self->src[self->pos]=='\'' ){
self->pos++;
self->col++;
}
int len =(int )self->pos-start ;
strncpy (t .lexeme ,self->src+start ,(size_t )len );
t .lexeme [len ]='\0' ;
t .kind =TK_INT ;
return t ;
}
if(c =='"' ){
self->pos++;
self->col++;
size_t n =0 ;
while(self->src[self->pos]&&self->src[self->pos]!='"' &&n <510 ){
if(self->src[self->pos]=='\\' &&self->src[self->pos+1 ]){
t .lexeme [n ++]=self->src[self->pos++];
self->col++;
}
t .lexeme [n ++]=self->src[self->pos++];
self->col++;
}
if(self->src[self->pos]=='"' ){
self->pos++;
self->col++;
}
t .lexeme [n ]='\0' ;
t .kind =TK_STRING ;
return t ;
}
if(isdigit ((unsigned char )c )){
size_t n =0 ;
bool is_flt =false ;
if(c =='0' &&(self->src[self->pos+1 ]=='x' ||self->src[self->pos+1 ]=='X' )){
t .lexeme [n ++]=self->src[self->pos++];
t .lexeme [n ++]=self->src[self->pos++];
self->col+=2 ;
while(isxdigit ((unsigned char )self->src[self->pos])&&n <506 ){
t .lexeme [n ++]=self->src[self->pos++];
self->col++;
}
while((self->src[self->pos]=='u' ||self->src[self->pos]=='U' ||self->src[self->pos]=='l' ||self->src[self->pos]=='L' )&&n <510 ){
t .lexeme [n ++]=self->src[self->pos++];
self->col++;
}
t .lexeme [n ]='\0' ;
t .kind =TK_INT ;
return t ;
}
while((isdigit ((unsigned char )self->src[self->pos])||(self->src[self->pos]=='.' &&self->src[self->pos+1 ]!='.' ))&&n <506 ){
if(self->src[self->pos]=='.' )is_flt =true ;
t .lexeme [n ++]=self->src[self->pos++];
self->col++;
}
if(!is_flt ){
while((self->src[self->pos]=='u' ||self->src[self->pos]=='U' ||self->src[self->pos]=='l' ||self->src[self->pos]=='L' )&&n <510 ){
t .lexeme [n ++]=self->src[self->pos++];
self->col++;
}
}
t .lexeme [n ]='\0' ;
t .kind =is_flt ?TK_FLOAT :TK_INT ;
return t ;
}
if(isalpha ((unsigned char )c )||c =='_' ){
size_t n =0 ;
while((isalnum ((unsigned char )self->src[self->pos])||self->src[self->pos]=='_' )&&n <510 ){
t .lexeme [n ++]=self->src[self->pos++];
self->col++;
}
t .lexeme [n ]='\0' ;
if(strcmp (t .lexeme ,"fn")==0 )t .kind =TK_FN ;
else if(strcmp (t .lexeme ,"let")==0 )t .kind =TK_LET ;
else if(strcmp (t .lexeme ,"mut")==0 )t .kind =TK_MUT ;
else if(strcmp (t .lexeme ,"struct")==0 )t .kind =TK_STRUCT ;
else if(strcmp (t .lexeme ,"impl")==0 )t .kind =TK_IMPL ;
else if(strcmp (t .lexeme ,"enum")==0 )t .kind =TK_ENUM ;
else if(strcmp (t .lexeme ,"if")==0 )t .kind =TK_IF ;
else if(strcmp (t .lexeme ,"else")==0 )t .kind =TK_ELSE ;
else if(strcmp (t .lexeme ,"for")==0 )t .kind =TK_FOR ;
else if(strcmp (t .lexeme ,"in")==0 )t .kind =TK_IN ;
else if(strcmp (t .lexeme ,"while")==0 )t .kind =TK_WHILE ;
else if(strcmp (t .lexeme ,"return")==0 )t .kind =TK_RETURN ;
else if(strcmp (t .lexeme ,"match")==0 )t .kind =TK_MATCH ;
else if(strcmp (t .lexeme ,"defer")==0 )t .kind =TK_DEFER ;
else if(strcmp (t .lexeme ,"test")==0 )t .kind =TK_TEST ;
else if(strcmp (t .lexeme ,"bench")==0 )t .kind =TK_BENCH ;
else if(strcmp (t .lexeme ,"import")==0 )t .kind =TK_IMPORT ;
else if(strcmp (t .lexeme ,"say")==0 )t .kind =TK_SAY ;
else if(strcmp (t .lexeme ,"true")==0 )t .kind =TK_TRUE ;
else if(strcmp (t .lexeme ,"false")==0 )t .kind =TK_FALSE ;
else if(strcmp (t .lexeme ,"self")==0 )t .kind =TK_SELF ;
else t .kind =TK_IDENT ;
return t ;
}
self->pos++;
self->col++;
t .lexeme [0 ]=c ;
t .lexeme [1 ]='\0' ;
if(c =='(' )t .kind =TK_LPAREN ;
else if(c ==')' )t .kind =TK_RPAREN ;
else if(c ==123 )t .kind =TK_LBRACE ;
else if(c ==125 )t .kind =TK_RBRACE ;
else if(c =='[' )t .kind =TK_LBRACK ;
else if(c ==']' )t .kind =TK_RBRACK ;
else if(c ==':' )t .kind =TK_COLON ;
else if(c ==';' )t .kind =TK_SEMI ;
else if(c ==',' )t .kind =TK_COMMA ;
else if(c =='|' )t .kind =TK_PIPE ;
else if(c =='?' )t .kind =TK_QMARK ;
else if(c =='.' &&self->src[self->pos]=='.' &&self->src[self->pos+1 ]=='.' ){
self->pos+=2 ;
self->col+=2 ;
strcpy (t .lexeme ,"...");
t .kind =TK_OP ;
return t ;
}
else if(c =='.' &&self->src[self->pos]=='.' ){
self->pos++;
self->col++;
strcpy (t .lexeme ,"..");
t .kind =TK_DOTDOT ;
}
else if(c =='.' )t .kind =TK_DOT ;
else if(c =='-' &&self->src[self->pos]=='>' ){
self->pos++;
self->col++;
strcpy (t .lexeme ,"->");
t .kind =TK_ARROW ;
}
else if(c =='=' &&self->src[self->pos]=='>' ){
self->pos++;
self->col++;
strcpy (t .lexeme ,"=>");
t .kind =TK_FATARROW ;
}
else {
t .kind =TK_OP ;
}
return t ;
}
char* map_type(char* t){
if(strcmp (t ,"int")==0 )return "int64_t";
if(strcmp (t ,"float")==0 )return "double";
if(strcmp (t ,"bool")==0 )return "bool";
if(strcmp (t ,"string")==0 )return "String";
if(strcmp (t ,"List")==0 )return "IntList";
return t ;
}
void emit_interpolated_string(FILE* out, char* raw){
char *open_b =strchr (raw ,123 );
if(!open_b ||!strchr (open_b +1 ,125 )){
fprintf (out ,"\"%s\"",raw );
return ;
}
char fmt [2048 ]={
0 }
;
char args [2048 ]={
0 }
;
size_t fi =0 ;
const char *p =raw ;
while(*p ){
if(*p ==123 ){
const char *end =strchr (p +1 ,125 );
if(end ){
char expr [256 ]={
0 }
;
size_t elen =(size_t )(end -(p +1 ));
if(elen >=sizeof (expr ))elen =sizeof (expr )-1 ;
memcpy (expr ,p +1 ,elen );
fmt [fi ++]='%' ;
fmt [fi ++]='s' ;
if(args [0 ]!='\0' )strcat (args ,", ");
strcat (args ,expr );
p =end +1 ;
continue ;
}
}
fmt [fi ++]=*p ++;
}
fprintf (out ,"sdp_fmt(\"%s\", %s)",fmt ,args );
}
typedef struct CompilerState CompilerState;
struct CompilerState {
    char active_struct[128];
    char structs[64][128];
    int64_t struct_count;
    char defer_stmts[32][512];
    int64_t defer_count;
    char test_names[64][128];
    int64_t test_count;
    bool test_mode;
    char var_names[512][64];
    char var_types[512][64];
    int64_t var_ptrs[512];
    int64_t var_count;
    char imported_mods[64][128];
    int64_t imported_count;
};
void CompilerState_register_struct(CompilerState *self, char* name){
if(self->struct_count<64 ){
strcpy (self->structs[self->struct_count++],name );
}
}
bool CompilerState_is_struct(CompilerState *self, char* name){
for(int i =0 ;
i <self->struct_count;
i ++){
if(strcmp (self->structs[i ],name )==0 )return true ;
}
if(strcmp (name ,"Arena")==0 ||strcmp (name ,"ByteBuf")==0 ||strcmp (name ,"NvmProgram")==0 ||strcmp (name ,"String")==0 ||strcmp (name ,"IntList")==0 ||strcmp (name ,"StringList")==0 ||strcmp (name ,"Map")==0 ||strcmp (name ,"Channel")==0 ||strcmp (name ,"Lexer")==0 ||strcmp (name ,"CompilerState")==0 )return true ;
return false ;
}
void CompilerState_register_var(CompilerState *self, char* vname, char* vtype, int64_t is_ptr){
if(self->var_count<512 ){
strncpy (self->var_names[self->var_count],vname ,63 );
strncpy (self->var_types[self->var_count],vtype ,63 );
self->var_ptrs[self->var_count]=is_ptr ;
self->var_count++;
}
}
char* CompilerState_lookup_var(CompilerState *self, char* vname, int64_t* out_is_ptr){
for(int i =self->var_count-1 ;
i >=0 ;
i --){
if(strcmp (self->var_names[i ],vname )==0 ){
if(out_is_ptr )*out_is_ptr =self->var_ptrs[i ];
return self->var_types[i ];
}
}
return "";
}
bool CompilerState_has_imported(CompilerState *self, char* name){
for(int i =0 ;
i <self->imported_count;
i ++){
if(strcmp (self->imported_mods[i ],name )==0 )return true ;
}
return false ;
}
void CompilerState_mark_imported(CompilerState *self, char* name){
if(self->imported_count<64 ){
strncpy (self->imported_mods[self->imported_count++],name ,127 );
}
}
void CompilerState_emit_tokens(CompilerState *self, Token* toks, int64_t count, FILE* out, char* search_dir){
int i =0 ;
int brace_depth =0 ;
while(i <count &&toks [i ].kind !=TK_EOF ){
if(toks [i ].kind ==TK_PREPROC ){
fprintf (out ,"%s\n",toks [i ].lexeme );
i ++;
continue ;
}
if(toks [i ].kind ==TK_IMPORT &&i +1 <count &&toks [i +1 ].kind ==TK_IDENT ){
char *mod_name =toks [i +1 ].lexeme ;
if(!CompilerState_has_imported (self,mod_name )){
CompilerState_mark_imported (self,mod_name );
char mod_path [512 ];
snprintf (mod_path ,sizeof (mod_path ),"%s/%s.sdp",search_dir ,mod_name );
FILE *mf =fopen (mod_path ,"rb");
if(!mf ){
const char *home =getenv ("HOME");
snprintf (mod_path ,sizeof (mod_path ),"%s/sodiumplus-compiler/%s.sdp",home ?home :".",mod_name );
mf =fopen (mod_path ,"rb");
}
if(!mf ){
snprintf (mod_path ,sizeof (mod_path ),"libs/%s.sdp",mod_name );
mf =fopen (mod_path ,"rb");
}
if(mf ){
fseek (mf ,0 ,SEEK_END );
long sz =ftell (mf );
fseek (mf ,0 ,SEEK_SET );
char *mbuf =(char *)malloc ((size_t )sz +1 );
fread (mbuf ,1 ,(size_t )sz ,mf );
mbuf [sz ]='\0' ;
fclose (mf );
Lexer mlx ;
Lexer_init (&mlx ,mbuf );
Token *mtoks =(Token *)calloc (65536 ,sizeof (Token ));
int mcnt =0 ;
while(mcnt <65535 ){
mtoks [mcnt ]=Lexer_next (&mlx );
if(mtoks [mcnt ].kind ==TK_EOF )break ;
mcnt ++;
}
CompilerState_emit_tokens (self,mtoks ,mcnt ,out ,search_dir );
free (mtoks );
free (mbuf );
}
}
i +=2 ;
if(i <count &&toks [i ].kind ==TK_SEMI )i ++;
continue ;
}
if(toks [i ].kind ==TK_ENUM &&i +2 <count &&toks [i +1 ].kind ==TK_IDENT &&toks [i +2 ].kind ==TK_LBRACE ){
char *ename =toks [i +1 ].lexeme ;
fprintf (out ,"typedef enum \x7b\n");
i +=3 ;
while(i <count &&toks [i ].kind !=TK_RBRACE ){
fprintf (out ,"%s",toks [i ].lexeme );
if(toks [i ].kind ==TK_COMMA )fprintf (out ,"\n");
i ++;
}
fprintf (out ,"\n\x7d %s;\n",ename );
if(i <count &&toks [i ].kind ==TK_RBRACE )i ++;
continue ;
}
if(toks [i ].kind ==TK_STRUCT &&i +2 <count &&toks [i +1 ].kind ==TK_IDENT &&toks [i +2 ].kind ==TK_LBRACE ){
char *sname =toks [i +1 ].lexeme ;
CompilerState_register_struct (self,sname );
fprintf (out ,"typedef struct %s %s;\nstruct %s \x7b\n",sname ,sname ,sname );
i +=3 ;
while(i <count &&toks [i ].kind !=TK_RBRACE ){
if(toks [i ].kind ==TK_IDENT &&i +2 <count &&toks [i +1 ].kind ==TK_COLON ){
char *fname =toks [i ].lexeme ;
char *ftype =map_type (toks [i +2 ].lexeme );
fprintf (out ,"    %s",ftype );
i +=3 ;
while(i <count &&toks [i ].kind ==TK_OP &&strcmp (toks [i ].lexeme ,"*")==0 ){
fprintf (out ,"*");
i ++;
}
fprintf (out ," %s",fname );
while(i <count &&toks [i ].kind ==TK_LBRACK ){
fprintf (out ,"[");
i ++;
while(i <count &&toks [i ].kind !=TK_RBRACK ){
fprintf (out ,"%s",toks [i ].lexeme );
i ++;
}
if(i <count &&toks [i ].kind ==TK_RBRACK ){
fprintf (out ,"]");
i ++;
}
}
fprintf (out ,";\n");
if(i <count &&(toks [i ].kind ==TK_SEMI ||toks [i ].kind ==TK_COMMA ))i ++;
}
else {
i ++;
}
}
fprintf (out ,"\x7d;\n");
if(i <count &&toks [i ].kind ==TK_RBRACE )i ++;
continue ;
}
if(toks [i ].kind ==TK_IMPL &&i +2 <count &&toks [i +1 ].kind ==TK_IDENT &&toks [i +2 ].kind ==TK_LBRACE ){
strcpy (self->active_struct,toks [i +1 ].lexeme );
brace_depth =0 ;
i +=3 ;
continue ;
}
if(self->active_struct[0 ]!='\0' &&toks [i ].kind ==TK_RBRACE &&brace_depth ==0 ){
self->active_struct[0 ]='\0' ;
i ++;
continue ;
}
if(toks [i ].kind ==TK_TEST &&i +2 <count &&toks [i +1 ].kind ==TK_STRING &&toks [i +2 ].kind ==TK_LBRACE ){
int tid =self->test_count;
if(self->test_count<64 )strcpy (self->test_names[self->test_count++],toks [i +1 ].lexeme );
fprintf (out ,"void sdp_test_%d(void) \x7b\n",tid );
i +=3 ;
brace_depth ++;
continue ;
}
if(toks [i ].kind ==TK_BENCH &&i +2 <count &&toks [i +1 ].kind ==TK_STRING &&toks [i +2 ].kind ==TK_LBRACE ){
fprintf (out ,"\x7b\nint64_t _b_start = time_now_ms(); const char* _b_name = \"%s\";\n",toks [i +1 ].lexeme );
i +=3 ;
int depth =1 ;
int b_start =i ;
while(i <count &&depth >0 ){
if(toks [i ].kind ==TK_LBRACE )depth ++;
else if(toks [i ].kind ==TK_RBRACE ){
depth --;
if(depth ==0 ){
i ++;
break ;
}
}
i ++;
}
CompilerState_emit_tokens (self,toks +b_start ,(i -1 )-b_start ,out ,search_dir );
fprintf (out ,"\nprintf(\"[bench] %%s: %%lld ms\\n\", _b_name, (long long)(time_now_ms() - _b_start));\n\x7d\n");
continue ;
}
if(toks [i ].kind ==TK_DEFER ){
i ++;
char dbuf [512 ]={
0 }
;
while(i <count &&toks [i ].kind !=TK_SEMI ){
if(toks [i ].kind ==TK_STRING ){
strcat (dbuf ,"\"");
strcat (dbuf ,toks [i ].lexeme );
strcat (dbuf ,"\"");
}
else {
strcat (dbuf ,toks [i ].lexeme );
}
strcat (dbuf ," ");
i ++;
}
if(i <count &&toks [i ].kind ==TK_SEMI )i ++;
if(self->defer_count<32 )strcpy (self->defer_stmts[self->defer_count++],dbuf );
continue ;
}
if(toks [i ].kind ==TK_SAY ){
int say_line =toks [i ].line ;
i ++;
fprintf (out ,"println(");
while(i <count &&toks [i ].kind !=TK_SEMI &&toks [i ].kind !=TK_RBRACE &&toks [i ].line ==say_line ){
if(toks [i ].kind ==TK_STRING ){
emit_interpolated_string (out ,toks [i ].lexeme );
}
else {
fprintf (out ,"%s ",toks [i ].lexeme );
}
i ++;
}
fprintf (out ,");\n");
if(i <count &&toks [i ].kind ==TK_SEMI )i ++;
continue ;
}
if(toks [i ].kind ==TK_FN &&i +1 <count &&toks [i +1 ].kind ==TK_IDENT ){
char *fn_name =toks [i +1 ].lexeme ;
i +=2 ;
char params_buf [1024 ]={
0 }
;
if(i <count &&toks [i ].kind ==TK_LPAREN ){
i ++;
bool first_p =true ;
while(i <count &&toks [i ].kind !=TK_RPAREN ){
if(!first_p )strcat (params_buf ,", ");
first_p =false ;
if(toks [i ].kind ==TK_SELF &&self->active_struct[0 ]!='\0' ){
strcat (params_buf ,self->active_struct);
strcat (params_buf ," *self");
i ++;
}
else if(toks [i ].kind ==TK_IDENT &&i +2 <count &&toks [i +1 ].kind ==TK_COLON ){
char *pname =toks [i ].lexeme ;
char *raw_t =toks [i +2 ].lexeme ;
char *ptype =map_type (raw_t );
strcat (params_buf ,ptype );
i +=3 ;
int is_ptr =0 ;
while(i <count &&toks [i ].kind ==TK_OP &&strcmp (toks [i ].lexeme ,"*")==0 ){
strcat (params_buf ,"*");
is_ptr =1 ;
i ++;
}
strcat (params_buf ," ");
strcat (params_buf ,pname );
if(CompilerState_is_struct (self,raw_t )){
CompilerState_register_var (self,pname ,raw_t ,is_ptr );
}
}
else {
strcat (params_buf ,toks [i ].lexeme );
i ++;
}
if(i <count &&toks [i ].kind ==TK_COMMA )i ++;
}
if(i <count &&toks [i ].kind ==TK_RPAREN )i ++;
}
char ret_type [128 ]="void";
if(i <count &&toks [i ].kind ==TK_ARROW &&i +1 <count ){
strcpy (ret_type ,map_type (toks [i +1 ].lexeme ));
i +=2 ;
while(i <count &&toks [i ].kind ==TK_OP &&strcmp (toks [i ].lexeme ,"*")==0 ){
strcat (ret_type ,"*");
i ++;
}
}
if(strcmp (fn_name ,"main")==0 &&self->active_struct[0 ]=='\0' ){
if(self->test_mode){
fprintf (out ,"int sdp_user_main(int argc, char **argv) \x7b\n    sdp_argc = argc; sdp_argv = argv;\n");
}
else {
fprintf (out ,"int main(int argc, char **argv) \x7b\n    sdp_argc = argc; sdp_argv = argv;\n");
}
if(i <count &&toks [i ].kind ==TK_LBRACE ){
brace_depth ++;
i ++;
}
}
else if(self->active_struct[0 ]!='\0' ){
fprintf (out ,"%s %s_%s(%s)",ret_type ,self->active_struct,fn_name ,params_buf [0 ]?params_buf :"void");
}
else {
fprintf (out ,"%s %s(%s)",ret_type ,fn_name ,params_buf [0 ]?params_buf :"void");
}
continue ;
}
if(toks [i ].kind ==TK_LET ||toks [i ].kind ==TK_MUT ){
if(toks [i ].kind ==TK_LET &&i +1 <count &&toks [i +1 ].kind ==TK_MUT )i ++;
if(i +1 <count &&toks [i +1 ].kind ==TK_IDENT ){
char *vname =toks [i +1 ].lexeme ;
if(i +3 <count &&toks [i +2 ].kind ==TK_COLON ){
char *raw_t =toks [i +3 ].lexeme ;
char *vtype =map_type (raw_t );
fprintf (out ,"%s",vtype );
i +=4 ;
int is_ptr =0 ;
while(i <count &&toks [i ].kind ==TK_OP &&strcmp (toks [i ].lexeme ,"*")==0 ){
fprintf (out ,"*");
is_ptr =1 ;
i ++;
}
fprintf (out ," %s",vname );
if(CompilerState_is_struct (self,raw_t )){
CompilerState_register_var (self,vname ,raw_t ,is_ptr );
}
}
else {
fprintf (out ,"__auto_type %s",vname );
if(i +3 <count &&toks [i +2 ].kind ==TK_OP &&strcmp (toks [i +2 ].lexeme ,"=")==0 &&toks [i +3 ].kind ==TK_IDENT ){
char *rhs =toks [i +3 ].lexeme ;
char *under =strchr (rhs ,'_' );
if(under ){
char candidate [64 ]={
0 }
;
size_t clen =(size_t )(under -rhs );
if(clen >0 &&clen <63 ){
memcpy (candidate ,rhs ,clen );
if(CompilerState_is_struct (self,candidate )){
CompilerState_register_var (self,vname ,candidate ,0 );
}
}
}
}
i +=2 ;
}
continue ;
}
}
if(toks [i ].kind ==TK_IDENT &&CompilerState_is_struct (self,toks [i ].lexeme )&&i +1 <count &&toks [i +1 ].kind ==TK_IDENT ){
CompilerState_register_var (self,toks [i +1 ].lexeme ,toks [i ].lexeme ,0 );
}
if(toks [i ].kind ==TK_FOR &&i +5 <count &&toks [i +1 ].kind ==TK_IDENT &&toks [i +2 ].kind ==TK_IN ){
char *iter =toks [i +1 ].lexeme ;
char *start_expr =toks [i +3 ].lexeme ;
if(toks [i +4 ].kind ==TK_DOTDOT ){
char end_expr [256 ];
snprintf (end_expr ,sizeof (end_expr ),"%s",toks [i +5 ].lexeme );
int k =i +6 ;
while(k +1 <count &&toks [k ].kind ==TK_DOT &&toks [k +1 ].kind ==TK_IDENT ){
strncat (end_expr ,".",sizeof (end_expr )-strlen (end_expr )-1 );
strncat (end_expr ,toks [k +1 ].lexeme ,sizeof (end_expr )-strlen (end_expr )-1 );
k +=2 ;
}
fprintf (out ,"for (int64_t %s = %s; %s < %s; %s++)",iter ,start_expr ,iter ,end_expr ,iter );
i =k ;
continue ;
}
}
if(toks [i ].kind ==TK_SELF &&i +3 <count &&toks [i +1 ].kind ==TK_DOT &&toks [i +3 ].kind ==TK_LPAREN &&self->active_struct[0 ]!='\0' ){
fprintf (out ,"%s_%s(self",self->active_struct,toks [i +2 ].lexeme );
i +=4 ;
if(i <count &&toks [i ].kind !=TK_RPAREN )fprintf (out ,", ");
continue ;
}
if(toks [i ].kind ==TK_SELF &&i +2 <count &&toks [i +1 ].kind ==TK_DOT ){
fprintf (out ,"self->%s",toks [i +2 ].lexeme );
i +=3 ;
continue ;
}
if(toks [i ].kind ==TK_IDENT &&i +1 <count &&toks [i +1 ].kind ==TK_LPAREN ){
int scan =i +2 ;
int d =1 ;
while(scan <count &&d >0 ){
if(toks [scan ].kind ==TK_LPAREN )d ++;
else if(toks [scan ].kind ==TK_RPAREN )d --;
scan ++;
}
if(scan <count &&toks [scan ].kind ==TK_QMARK ){
fprintf (out ,"sdp_try(");
}
}
if(toks [i ].kind ==TK_IDENT &&i +3 <count &&toks [i +1 ].kind ==TK_DOT &&toks [i +2 ].kind ==TK_IDENT &&toks [i +3 ].kind ==TK_LPAREN ){
char *obj =toks [i ].lexeme ;
char *meth =toks [i +2 ].lexeme ;
if(strcmp (obj ,"File")==0 ){
fprintf (out ,"file_%s(",meth );
i +=4 ;
continue ;
}
if(strcmp (obj ,"Args")==0 ){
fprintf (out ,"args_%s(",meth );
i +=4 ;
continue ;
}
if(strcmp (obj ,"Time")==0 ){
fprintf (out ,"time_%s(",meth );
i +=4 ;
continue ;
}
if(strcmp (obj ,"Regex")==0 ){
fprintf (out ,"regex_%s(",meth );
i +=4 ;
continue ;
}
if(strcmp (obj ,"Json")==0 ){
fprintf (out ,"json_%s(",meth );
i +=4 ;
continue ;
}
if(strcmp (obj ,"Http")==0 ){
fprintf (out ,"http_%s(",meth );
i +=4 ;
continue ;
}
if(CompilerState_is_struct (self,obj )){
fprintf (out ,"%s_%s(",obj ,meth );
i +=4 ;
continue ;
}
int is_ptr =0 ;
char *stype =CompilerState_lookup_var (self,obj ,&is_ptr );
if(stype [0 ]=='\0' ){
stype ="IntList";
if(strcmp (obj ,"m")==0 ||strcmp (obj ,"parsed")==0 ||strcmp (obj ,"map")==0 )stype ="Map";
else if(strcmp (obj ,"ch")==0 ||strcmp (obj ,"chan")==0 )stype ="Channel";
else if(strcmp (obj ,"s")==0 ||strcmp (obj ,"str")==0 )stype ="String";
}
if(is_ptr ){
fprintf (out ,"%s_%s(%s",stype ,meth ,obj );
}
else {
fprintf (out ,"%s_%s(&%s",stype ,meth ,obj );
}
if(i +4 <count &&toks [i +4 ].kind !=TK_RPAREN )fprintf (out ,", ");
i +=4 ;
continue ;
}
if(toks [i ].kind ==TK_STRING ){
emit_interpolated_string (out ,toks [i ].lexeme );
i ++;
continue ;
}
if(toks [i ].kind ==TK_LBRACE ){
brace_depth ++;
fprintf (out ,"\x7b\n");
i ++;
continue ;
}
if(toks [i ].kind ==TK_RBRACE ){
if(brace_depth ==1 &&self->defer_count>0 ){
for(int d =self->defer_count-1 ;
d >=0 ;
d --){
fprintf (out ,"    %s;\n",self->defer_stmts[d ]);
}
self->defer_count=0 ;
}
brace_depth --;
fprintf (out ,"\x7d\n");
i ++;
continue ;
}
if(toks [i ].kind ==TK_SEMI ){
if(i >0 &&toks [i -1 ].kind ==TK_QMARK )fprintf (out ,")");
fprintf (out ,";\n");
i ++;
continue ;
}
fprintf (out ,"%s",toks [i ].lexeme );
if(toks [i ].kind ==TK_STRUCT ||toks [i ].kind ==TK_ENUM ||toks [i ].kind ==TK_IDENT ||toks [i ].kind ==TK_INT ||toks [i ].kind ==TK_FLOAT ||toks [i ].kind ==TK_RETURN ||toks [i ].kind ==TK_ELSE ||toks [i ].kind ==TK_TRUE ||toks [i ].kind ==TK_FALSE ){
fprintf (out ," ");
}
i ++;
}
}
void get_stem(char* path, char* out, size_t max_len){
const char *slash =strrchr (path ,'/' );
const char *base =slash ?slash +1 :path ;
strncpy (out ,base ,max_len -1 );
out [max_len -1 ]='\0' ;
char *dot =strrchr (out ,'.' );
if(dot )*dot ='\0' ;
}
bool has_explicit_main(Token* toks, int64_t count){
for(int i =0 ;
i +1 <count ;
i ++){
if(toks [i ].kind ==TK_FN &&toks [i +1 ].kind ==TK_IDENT &&strcmp (toks [i +1 ].lexeme ,"main")==0 ){
return true ;
}
}
return false ;
}
bool compile_sdp_file(char* input_path, char* output_bin, char* target_arch, bool check_only, bool test_mode){
FILE *in=fopen (input_path ,"rb");
if(!in){
fprintf (stderr ,"error: cannot open '%s'\n",input_path );
return false ;
}
fseek (in,0 ,SEEK_END );
long sz =ftell (in);
fseek (in,0 ,SEEK_SET );
char *src =(char *)malloc ((size_t )sz +1 );
fread (src ,1 ,(size_t )sz ,in);
src [sz ]='\0' ;
fclose (in);
char search_dir [512 ]=".";
const char *slash =strrchr (input_path ,'/' );
if(slash ){
size_t dlen =(size_t )(slash -input_path );
if(dlen >=sizeof (search_dir ))dlen =sizeof (search_dir )-1 ;
memcpy (search_dir ,input_path ,dlen );
search_dir [dlen ]='\0' ;
}
Lexer lx ;
Lexer_init (&lx ,src );
Token *toks =(Token *)calloc (65536 ,sizeof (Token ));
int count =0 ;
while(count <65535 ){
toks [count ]=Lexer_next (&lx );
if(toks [count ].kind ==TK_EOF )break ;
count ++;
}
const char *pfx =getenv ("PREFIX");
if(!pfx )pfx ="/tmp";
char ir_file [512 ];
if(getenv ("PREFIX"))snprintf (ir_file ,sizeof (ir_file ),"%s/tmp/sodiumplus_build.c",pfx );
else snprintf (ir_file ,sizeof (ir_file ),"/tmp/sodiumplus_build.c");
FILE *out =fopen (ir_file ,"w");
if(!out ){
fprintf (stderr ,"error: cannot write temp IR %s\n",ir_file );
return false ;
}
CompilerState state ;
memset (&state ,0 ,sizeof (CompilerState ));
state .test_mode =test_mode ;
bool implicit_main =(!test_mode &&!has_explicit_main (toks ,count ));
if(implicit_main ){
int split =0 ;
while(split <count &&(toks [split ].kind ==TK_IMPORT ||toks [split ].kind ==TK_PREPROC )){
if(toks [split ].kind ==TK_IMPORT ){
split +=2 ;
if(split <count &&toks [split ].kind ==TK_SEMI )split ++;
}
else {
split ++;
}
}
if(split ==0 ){
Token imp [3 ];
memset (imp ,0 ,sizeof (imp ));
imp [0 ].kind =TK_IMPORT ;
strcpy (imp [0 ].lexeme ,"import");
imp [1 ].kind =TK_IDENT ;
strcpy (imp [1 ].lexeme ,"sdp_std");
imp [2 ].kind =TK_SEMI ;
strcpy (imp [2 ].lexeme ,";");
CompilerState_emit_tokens (&state ,imp ,3 ,out ,search_dir );
}
else {
CompilerState_emit_tokens (&state ,toks ,split ,out ,search_dir );
}
fprintf (out ,"\nint main(int argc, char **argv) \x7b\n    sdp_argc = argc; sdp_argv = argv;\n");
CompilerState_emit_tokens (&state ,toks +split ,count -split ,out ,search_dir );
fprintf (out ,"\n    return 0;\n\x7d\n");
}
else {
CompilerState_emit_tokens (&state ,toks ,count ,out ,search_dir );
}
if(test_mode ){
fprintf (out ,"\nint main(void) \x7b\n");
for(int t =0 ;
t <state .test_count ;
t ++){
fprintf (out ,"    printf(\"[test] %s ... \"); sdp_test_%d(); printf(\"ok\\n\");\n",state .test_names [t ],t );
}
fprintf (out ,"    return 0;\n\x7d\n");
}
fclose (out );
char cmd [1024 ];
if(check_only )snprintf (cmd ,sizeof (cmd ),"clang -fsyntax-only -Wno-everything \"%s\"",ir_file );
else if(strcmp (target_arch ,"native")!=0 )snprintf (cmd ,sizeof (cmd ),"clang -O3 -target %s-linux-gnu -Wno-everything -pthread -lm \"%s\" -o \"%s\"",target_arch ,ir_file ,output_bin );
else snprintf (cmd ,sizeof (cmd ),"clang -O3 -Wno-everything -pthread -lm \"%s\" -o \"%s\"",ir_file ,output_bin );
int rc =system (cmd );
remove (ir_file );
free (toks );
free (src );
return rc ==0 ;
}
static struct termios sdp_orig_termios ;
void sdp_tui_disable_raw(void){
tcsetattr (STDIN_FILENO ,TCSAFLUSH ,&sdp_orig_termios );
printf ("\x1b[?25h\x1b[0m\n");
}
void sdp_tui_edit(char* filename){
char lines [512 ][512 ];
memset (lines ,0 ,sizeof (lines ));
int line_count =1 ;
FILE *f =fopen (filename ,"r");
if(f ){
line_count =0 ;
while(line_count <512 &&fgets (lines [line_count ],512 ,f )){
lines [line_count ][strcspn (lines [line_count ],"\r\n")]='\0' ;
line_count ++;
}
if(line_count ==0 )line_count =1 ;
fclose (f );
}
tcgetattr (STDIN_FILENO ,&sdp_orig_termios );
atexit (sdp_tui_disable_raw );
struct termios raw =sdp_orig_termios ;
raw .c_iflag &=~(BRKINT |ICRNL |INPCK |ISTRIP |IXON );
raw .c_oflag &=~(OPOST );
raw .c_cflag |=(CS8 );
raw .c_lflag &=~(ECHO |ICANON |IEXTEN |ISIG );
tcsetattr (STDIN_FILENO ,TCSAFLUSH ,&raw );
int cx =0 ;
int cy =0 ;
char status [128 ]="Ctrl+S: Save | Ctrl+Q: Quit";
while(1 ){
printf ("\x1b[2J\x1b[H");
printf ("\x1b[7m sodiumplus edit - %s (%d lines) | %s \x1b[0m\r\n",filename ,line_count ,status );
for(int i =0 ;
i <line_count ;
i ++)printf ("\x1b[90m%3d |\x1b[0m %s\r\n",i +1 ,lines [i ]);
printf ("\x1b[%d;%dH",cy +2 ,cx +7 );
fflush (stdout );
char c ;
if(read (STDIN_FILENO ,&c ,1 )!=1 )break ;
if(c ==17 )break ;
if(c ==19 ){
FILE *out =fopen (filename ,"w");
if(out ){
for(int i =0 ;
i <line_count ;
i ++)fprintf (out ,"%s\n",lines [i ]);
fclose (out );
snprintf (status ,sizeof (status ),"saved %s",filename );
}
}
else if(c =='\r' ||c =='\n' ){
if(line_count <511 ){
for(int i =line_count ;
i >cy +1 ;
i --)strcpy (lines [i ],lines [i -1 ]);
strcpy (lines [cy +1 ],&lines [cy ][cx ]);
lines [cy ][cx ]='\0' ;
line_count ++;
cy ++;
cx =0 ;
}
}
else if(c ==127 ||c ==8 ){
if(cx >0 ){
memmove (&lines [cy ][cx -1 ],&lines [cy ][cx ],strlen (&lines [cy ][cx ])+1 );
cx --;
}
else if(cy >0 ){
int prev_len =(int )strlen (lines [cy -1 ]);
strncat (lines [cy -1 ],lines [cy ],511 -(size_t )prev_len );
for(int i =cy ;
i <line_count -1 ;
i ++)strcpy (lines [i ],lines [i +1 ]);
line_count --;
cy --;
cx =prev_len ;
}
}
else if(c ==27 ){
char seq [2 ];
if(read (STDIN_FILENO ,&seq [0 ],1 )==1 &&read (STDIN_FILENO ,&seq [1 ],1 )==1 &&seq [0 ]=='[' ){
if(seq [1 ]=='A' &&cy >0 )cy --;
if(seq [1 ]=='B' &&cy <line_count -1 )cy ++;
if(seq [1 ]=='C' &&cx <(int )strlen (lines [cy ]))cx ++;
if(seq [1 ]=='D' &&cx >0 )cx --;
if(cx >(int )strlen (lines [cy ]))cx =(int )strlen (lines [cy ]);
}
}
else if(c >=32 &&c <=126 ){
int len =(int )strlen (lines [cy ]);
if(len <510 ){
memmove (&lines [cy ][cx +1 ],&lines [cy ][cx ],(size_t )(len -cx +1 ));
lines [cy ][cx ]=c ;
cx ++;
}
}
}
}
void init_project(char* name){
char cmd [512 ];
snprintf (cmd ,sizeof (cmd ),"mkdir -p \"%s/src\" \"%s/libs\"",name ,name );
system (cmd );
char main_p [512 ];
snprintf (main_p ,sizeof (main_p ),"%s/src/main.sdp",name );
FILE *f =fopen (main_p ,"w");
fprintf (f ,"say \"Hello from SodiumPlus 1.0!\"\n");
fclose (f );
char deps_p [512 ];
snprintf (deps_p ,sizeof (deps_p ),"%s/sodiumplus.deps",name );
FILE *d =fopen (deps_p ,"w");
fprintf (d ,"# SodiumPlus dependencies\n");
fclose (d );
printf ("created %s/\n",name );
}
void run_repl(void){
printf ("sodiumplus 1.0 (exit to quit)\n");
char line [1024 ];
const char *pfx =getenv ("PREFIX");
if(!pfx )pfx ="/tmp";
char r_src [512 ];
char r_bin [512 ];
if(getenv ("PREFIX")){
snprintf (r_src ,sizeof (r_src ),"%s/tmp/sdp_repl.sdp",pfx );
snprintf (r_bin ,sizeof (r_bin ),"%s/tmp/sdp_repl_bin",pfx );
}
else {
snprintf (r_src ,sizeof (r_src ),"/tmp/sdp_repl.sdp");
snprintf (r_bin ,sizeof (r_bin ),"/tmp/sdp_repl_bin");
}
while(1 ){
printf ("> ");
fflush (stdout );
if(!fgets (line ,sizeof (line ),stdin ))break ;
line [strcspn (line ,"\r\n")]='\0' ;
if(strcmp (line ,"exit")==0 ||strcmp (line ,"quit")==0 )break ;
if(line [0 ]=='\0' )continue ;
FILE *tmp =fopen (r_src ,"w");
if(!tmp )continue ;
if(strstr (line ,"println")||strncmp (line ,"say ",4 )==0 ||strchr (line ,';' )){
fprintf (tmp ,"import sdp_std;\nfn main() \x7b\n    %s;\n\x7d\n",line );
}
else {
fprintf (tmp ,"import sdp_std;\nfn main() \x7b\n    println(%s);\n\x7d\n",line );
}
fclose (tmp );
if(compile_sdp_file (r_src ,r_bin ,"native",false ,false ))system (r_bin );
remove (r_src );
remove (r_bin );
}
}
int main(int argc, char **argv) {
    sdp_argc = argc; sdp_argv = argv;
if(argc <2 ){
printf ("sodiumplus 1.0 (NativeVM + Direct ELF64)\n");
printf ("  sodiumplus native <file.sdp> [out] [--arch x64|arm64]\n");
printf ("  sodiumplus jar <app.jar>\n");
printf ("  sodiumplus jar2jpr <app.jar> [out.sdp]\n");
printf ("  sodiumplus plugins\n");
printf ("  sodiumplus vm <file.nvmc>\n");
printf ("  sodiumplus run [file.sdp] | sodiumplus <file.sdp> [-o out]\n");
return 0 ;
}
if(strcmp (argv [1 ],"native")==0 &&argc >=3 ){
char stem [256 ];
get_stem (argv [2 ],stem ,sizeof (stem ));
char out_p [300 ];
snprintf (out_p ,sizeof (out_p ),"./%s",stem );
char arch [64 ]="native";
for(int i =3 ;
i <argc ;
i ++){
if(strcmp (argv [i ],"-o")==0 &&i +1 <argc )snprintf (out_p ,sizeof (out_p ),"%s",argv [++i ]);
else if(strcmp (argv [i ],"--arch")==0 &&i +1 <argc )snprintf (arch ,sizeof (arch ),"%s",argv [++i ]);
else if(argv [i ][0 ]!='-' )snprintf (out_p ,sizeof (out_p ),"%s",argv [i ]);
}
if(native_compile_file (argv [2 ],out_p ,arch )){
printf ("built native ELF (zero Clang): %s\n",out_p );
return 0 ;
}
return 1 ;
}
if(strcmp (argv [1 ],"jar2jpr")==0 &&argc >=3 ){
char out_jpr [300 ];
if(argc >=4 )snprintf (out_jpr ,sizeof (out_jpr ),"%s",argv [3 ]);
else {
char st [256 ];
get_stem (argv [2 ],st ,sizeof (st ));
snprintf (out_jpr ,sizeof (out_jpr ),"plugins/%s.sdp",st );
}
return (int )nvm_jar2jpr (argv [2 ],out_jpr );
}
if(strcmp (argv [1 ],"plugins")==0 ){
jpr_list_plugins ();
return 0 ;
}
if(strcmp (argv [1 ],"jar")==0 &&argc >=3 )return (int )nvm_run_jar (argv [2 ]);
if(strcmp (argv [1 ],"vm")==0 &&argc >=3 ){
NvmProgram p ;
memset (&p ,0 ,sizeof (NvmProgram ));
if(strstr (argv [2 ],".sdp")){
if(nvm_compile_jpp (argv [2 ],&p )){
printf ("[nativevm .sdp JIT] -> %lld\n",(long long )nvm_run (&p ));
return 0 ;
}
return 1 ;
}
if(nvm_load_cache (argv [2 ],&p )){
printf ("[nativevm .nvmc] -> %lld\n",(long long )nvm_run (&p ));
return 0 ;
}
return 1 ;
}
if(strcmp (argv [1 ],"win64")==0 &&argc >=3 ){
char *out_exe =(argc >=4 )?argv [3 ]:"./app.exe";
if(win64_compile_file (argv [2 ],out_exe )){
printf ("built Windows PE32+: %s\n",out_exe );
return 0 ;
}
return 1 ;
}
if(strcmp (argv [1 ],"apk")==0 &&argc >=3 ){
char *out_apk =(argc >=4 )?argv [3 ]:"./app.apk";
if(emit_android_apk (argv [2 ],out_apk )){
printf ("built zipaligned Android .apk (AXML + arm64 .so): %s\n",out_apk );
return 0 ;
}
return 1 ;
}
if(strcmp (argv [1 ],"bench")==0 &&argc >=3 ){
int64_t t0 =time_now_ms ();
native_compile_file (argv [2 ],"./.sdp_b","native");
int64_t t1 =time_now_ms ();
int64_t r0 =time_now_ms ();
system ("./.sdp_b");
int64_t r1 =time_now_ms ();
struct stat st ;
stat ("./.sdp_b",&st );
printf ("[bench sodiumplus-native] compile: %lld ms | run: %lld ms | size: %lld bytes\n",(long long )(t1 -t0 ),(long long )(r1 -r0 ),(long long )st .st_size );
remove ("./.sdp_b");
return 0 ;
}
if(strcmp (argv [1 ],"repl")==0 ){
run_repl ();
return 0 ;
}
if(strcmp (argv [1 ],"edit")==0 &&argc >=3 ){
sdp_tui_edit (argv [2 ]);
return 0 ;
}
if(strcmp (argv [1 ],"init")==0 &&argc >=3 ){
init_project (argv [2 ]);
return 0 ;
}
if(strcmp (argv [1 ],"add")==0 &&argc >=3 ){
char cmd [1024 ];
snprintf (cmd ,sizeof (cmd ),"mkdir -p libs && git clone --depth 1 \"%s\" libs/$(basename \"%s\" .git) && echo \"%s\" >> sodiumplus.deps",argv [2 ],argv [2 ],argv [2 ]);
return system (cmd );
}
if(strcmp (argv [1 ],"check")==0 &&argc >=3 ){
if(compile_sdp_file (argv [2 ],"","native",true ,false )){
printf ("ok: %s\n",argv [2 ]);
return 0 ;
}
return 1 ;
}
if(strcmp (argv [1 ],"test")==0 ){
char *target =(argc >=3 )?argv [2 ]:"src/main.sdp";
const char *pfx =getenv ("PREFIX");
if(!pfx )pfx ="/tmp";
char tbin [512 ];
if(getenv ("PREFIX"))snprintf (tbin ,sizeof (tbin ),"%s/tmp/sdp_test_runner",pfx );
else snprintf (tbin ,sizeof (tbin ),"/tmp/sdp_test_runner");
if(!compile_sdp_file (target ,tbin ,"native",false ,true ))return 1 ;
int rc =system (tbin );
remove (tbin );
return rc ;
}
if(strcmp (argv [1 ],"run")==0 ){
char *target =(argc >=3 )?argv [2 ]:"src/main.sdp";
if(strstr (target ,".jar"))return (int )nvm_run_jar (target );
char stem [256 ];
get_stem (target ,stem ,sizeof (stem ));
char out_path [300 ];
snprintf (out_path ,sizeof (out_path ),"./%s",stem );
FILE *tf =fopen (target ,"rb");
bool has_c_inc =false ;
if(tf ){
char probe [4096 ];
size_t n =fread (probe ,1 ,4095 ,tf );
probe [n ]=0 ;
fclose (tf );
if(strstr (probe ,"#include")||strstr (probe ,"struct ")||strstr (probe ,"sdp_std"))has_c_inc =true ;
}
if(!has_c_inc &&native_compile_file (target ,out_path ,"native")){
return system (out_path );
}
if(!compile_sdp_file (target ,out_path ,"native",false ,false ))return 1 ;
return system (out_path );
}
char stem [256 ];
get_stem (argv [1 ],stem ,sizeof (stem ));
char out_path [300 ];
snprintf (out_path ,sizeof (out_path ),"./%s",stem );
char target_arch [64 ]="native";
for(int i =2 ;
i <argc ;
i ++){
if(strcmp (argv [i ],"-o")==0 &&i +1 <argc )snprintf (out_path ,sizeof (out_path ),"%s",argv [++i ]);
else if(strcmp (argv [i ],"--target")==0 &&i +1 <argc )snprintf (target_arch ,sizeof (target_arch ),"%s",argv [++i ]);
}
if(!compile_sdp_file (argv [1 ],out_path ,target_arch ,false ,false ))return 1 ;
printf ("built %s\n",out_path );
return 0 ;
}
