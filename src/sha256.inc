/* Minimal SHA-256 implementation for Ελληνικά-C integrity metadata.
 * No external crypto library is required. This is used for content integrity
 * and reproducibility metadata; it is not a signature/authentication primitive. */
typedef struct {
    uint32_t h[8];
    uint64_t bits;
    unsigned char block[64];
    size_t used;
} EllSha256;

static uint32_t ell_rotr32(uint32_t x,unsigned n){return (x>>n)|(x<<(32u-n));}
static uint32_t ell_be32(const unsigned char *p){return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|(uint32_t)p[3];}
static void ell_put_be32(unsigned char *p,uint32_t x){p[0]=(unsigned char)(x>>24);p[1]=(unsigned char)(x>>16);p[2]=(unsigned char)(x>>8);p[3]=(unsigned char)x;}
static const uint32_t ELL_SHA256_K[64]={
0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u};
static void ell_sha256_compress(EllSha256 *s,const unsigned char b[64]){
    uint32_t w[64];for(int i=0;i<16;i++)w[i]=ell_be32(b+4*i);
    for(int i=16;i<64;i++){uint32_t a=w[i-15],z=w[i-2];uint32_t s0=ell_rotr32(a,7)^ell_rotr32(a,18)^(a>>3);uint32_t s1=ell_rotr32(z,17)^ell_rotr32(z,19)^(z>>10);w[i]=w[i-16]+s0+w[i-7]+s1;}
    uint32_t a=s->h[0],c=s->h[1],d=s->h[2],e=s->h[3],f=s->h[4],g=s->h[5],h=s->h[6],i=s->h[7];
    for(int t=0;t<64;t++){uint32_t S1=ell_rotr32(f,6)^ell_rotr32(f,11)^ell_rotr32(f,25);uint32_t ch=(f&g)^((~f)&h);uint32_t t1=i+S1+ch+ELL_SHA256_K[t]+w[t];uint32_t S0=ell_rotr32(a,2)^ell_rotr32(a,13)^ell_rotr32(a,22);uint32_t maj=(a&c)^(a&d)^(c&d);uint32_t t2=S0+maj;i=h;h=g;g=f;f=e+t1;e=d;d=c;c=a;a=t1+t2;}
    s->h[0]+=a;s->h[1]+=c;s->h[2]+=d;s->h[3]+=e;s->h[4]+=f;s->h[5]+=g;s->h[6]+=h;s->h[7]+=i;
}
static void ell_sha256_init(EllSha256 *s){static const uint32_t iv[8]={0x6a09e667u,0xbb67ae85u,0x3c6ef372u,0xa54ff53au,0x510e527fu,0x9b05688cu,0x1f83d9abu,0x5be0cd19u};memcpy(s->h,iv,sizeof(iv));s->bits=0;s->used=0;}
static void ell_sha256_update(EllSha256 *s,const void *data,size_t n){const unsigned char *p=(const unsigned char*)data;s->bits+=(uint64_t)n*8u;while(n){size_t take=64u-s->used;if(take>n)take=n;memcpy(s->block+s->used,p,take);s->used+=take;p+=take;n-=take;if(s->used==64){ell_sha256_compress(s,s->block);s->used=0;}}}
static void ell_sha256_final(EllSha256 *s,unsigned char out[32]){uint64_t bits=s->bits;s->block[s->used++]=0x80;if(s->used>56){while(s->used<64)s->block[s->used++]=0;ell_sha256_compress(s,s->block);s->used=0;}while(s->used<56)s->block[s->used++]=0;for(int j=7;j>=0;j--)s->block[s->used++]=(unsigned char)(bits>>(j*8));ell_sha256_compress(s,s->block);for(int j=0;j<8;j++)ell_put_be32(out+4*j,s->h[j]);}
static void ell_sha256_hex(const unsigned char digest[32],char out[65]){static const char h[]="0123456789abcdef";for(int i=0;i<32;i++){out[i*2]=h[digest[i]>>4];out[i*2+1]=h[digest[i]&15];}out[64]='\0';}
static int file_sha256_hex(const char *path,char out[65]){FILE *f=os_fopen(path,"rb");if(!f)return -1;EllSha256 s;ell_sha256_init(&s);unsigned char buf[32768];for(;;){size_t n=fread(buf,1,sizeof(buf),f);if(n)ell_sha256_update(&s,buf,n);if(n<sizeof(buf)){if(ferror(f)){fclose(f);return -1;}break;}}fclose(f);unsigned char d[32];ell_sha256_final(&s,d);ell_sha256_hex(d,out);return 0;}
