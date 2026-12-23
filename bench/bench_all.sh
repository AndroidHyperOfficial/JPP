#!/data/data/com.termux/files/usr/bin/sh
set -e
mkdir -p ./_btmp
trap 'rm -rf ./_btmp' EXIT

# Tiny nanosecond helper (uses date +%s%N fallback if no clang/gcc)
now_ns() {
  if [ -x ./_btmp/ns ]; then ./_btmp/ns
  elif command -v python3 >/dev/null 2>&1; then python3 -c "import time;print(time.monotonic_ns())"
  else date +%s%N; fi
}
ms_diff() { awk -v a="$1" -v b="$2" 'BEGIN{printf "%.3f", (b-a)/1000000.0}'; }
if command -v clang >/dev/null 2>&1; then
  printf '#include <stdio.h>\n#include <time.h>\nint main(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);printf("%%lld\\n",(long long)t.tv_sec*1000000000LL+t.tv_nsec);}\n' > ./_btmp/ns.c
  clang -O2 ./_btmp/ns.c -o ./_btmp/ns
fi

printf "\n%-18s | %-11s | %-10s | %-10s | %-10s\n" "Toolchain" "Compile(ms)" "sum50k x500" "divmod x100" "bw50k x200"
printf "%-18s-+-%-11s-+-%-10s-+-%-10s-+-%-10s\n" "------------------" "-----------" "----------" "----------" "----------"

# 1) JPP NativeVM JIT (from live ./jpp se-aggr / se-bench / se-rt)
if [ -x ./jpp ]; then
  AG=$(./jpp se-aggr)
  JC=$(printf "%s" "$AG" | sed -n 's/.*compile_3fns=\([0-9.]*\)ms.*/\1/p')
  SB=$(./jpp se-bench)
  SR=$(./jpp se-rt)
  JS=$(printf "%s" "$SB" | sed -n 's/.*sum50k x500=[^ ]* \([0-9]*\)ms.*/\1.000/p')
  JD=$(printf "%s" "$SR" | sed -n 's/.*divmod=[^)]*(\([0-9]*\)ms).*/\1.000/p')
  JB=$(printf "%s" "$SR" | sed -n 's/.*bw=[^)]*(\([0-9]*\)ms).*/\1.000/p')
  printf "%-18s | %-11s | %-10s | %-10s | %-10s\n" "JPP NativeVM JIT" "${JC}ms" "${JS}ms" "${JD}ms" "${JB}ms"
  t0=$(now_ns); ./jpp native bench/aggressive_se.jpp -o ./_btmp/jpp_aot >/dev/null; t1=$(now_ns)
  r0=$(now_ns); ./_btmp/jpp_aot >/dev/null; r1=$(now_ns)
  printf "%-18s | %-11s | %-10s | %-10s | %-10s\n" "JPP Native ELF" "$(ms_diff $t0 $t1)ms" "$(ms_diff $r0 $r1)ms" "-" "-"
fi

# 2) Clang / GCC (-O3)
cat <<'EOF_C' > ./_btmp/b.c
#include <stdio.h>
#include <stdint.h>
#include <time.h>
static double ms(struct timespec a, struct timespec b){return ((b.tv_sec-a.tv_sec)*1e9+(b.tv_nsec-a.tv_nsec))/1e6;}
__attribute__((noinline)) static int32_t f_sum(int32_t n){int32_t s=0;for(int32_t i=1;i<=n;i++){s+=i;__asm__ volatile("":"+r"(s));}return s;}
__attribute__((noinline)) static int32_t f_dm(int32_t n){int32_t a=0;for(int32_t i=1;i<=n;i++){a+=(i/7)+(i%7);__asm__ volatile("":"+r"(a));}return a;}
__attribute__((noinline)) static int32_t f_bw(int32_t n){int32_t x=1;for(int32_t i=1;i<=n;i++){x=((x^i)<<1)&0x7FFF;__asm__ volatile("":"+r"(x));}return x;}
int main(void){
  struct timespec t0,t1,t2,t3,t4,t5; volatile int32_t r=0;
  clock_gettime(CLOCK_MONOTONIC,&t0); for(int k=0;k<500;k++) r=f_sum(50000); clock_gettime(CLOCK_MONOTONIC,&t1);
  clock_gettime(CLOCK_MONOTONIC,&t2); for(int k=0;k<100;k++) r=f_dm(10000); clock_gettime(CLOCK_MONOTONIC,&t3);
  clock_gettime(CLOCK_MONOTONIC,&t4); for(int k=0;k<200;k++) r=f_bw(50000); clock_gettime(CLOCK_MONOTONIC,&t5);
  printf("%.3fms %.3fms %.3fms\n",ms(t0,t1),ms(t2,t3),ms(t4,t5)); (void)r; return 0;
}
EOF_C
for CC in clang gcc; do
  if command -v "$CC" >/dev/null 2>&1; then
    t0=$(now_ns); "$CC" -O3 ./_btmp/b.c -o ./_btmp/b_cc; t1=$(now_ns)
    set -- $(./_btmp/b_cc)
    printf "%-18s | %-11s | %-10s | %-10s | %-10s\n" "$CC -O3" "$(ms_diff $t0 $t1)ms" "$1" "$2" "$3"
  fi
done

# 3) Rust (rustc -O)
if command -v rustc >/dev/null 2>&1; then
  cat <<'EOF_RS' > ./_btmp/b.rs
use std::hint::black_box;
use std::time::Instant;
#[inline(never)] fn f_sum(n:i32)->i32{let mut s=0i32;for i in 1..=n{s=black_box(s.wrapping_add(i));}s}
#[inline(never)] fn f_dm(n:i32)->i32{let mut a=0i32;for i in 1..=n{a=black_box(a.wrapping_add(i/7+i%7));}a}
#[inline(never)] fn f_bw(n:i32)->i32{let mut x=1i32;for i in 1..=n{x=black_box(((x^i)<<1)&0x7FFF);}x}
fn main(){
  let t0=Instant::now(); for _ in 0..500{black_box(f_sum(50000));} let d0=t0.elapsed().as_secs_f64()*1000.0;
  let t1=Instant::now(); for _ in 0..100{black_box(f_dm(10000));} let d1=t1.elapsed().as_secs_f64()*1000.0;
  let t2=Instant::now(); for _ in 0..200{black_box(f_bw(50000));} let d2=t2.elapsed().as_secs_f64()*1000.0;
  println!("{:.3}ms {:.3}ms {:.3}ms",d0,d1,d2);
}
EOF_RS
  t0=$(now_ns); rustc -O ./_btmp/b.rs -o ./_btmp/b_rs; t1=$(now_ns)
  set -- $(./_btmp/b_rs)
  printf "%-18s | %-11s | %-10s | %-10s | %-10s\n" "rustc -O" "$(ms_diff $t0 $t1)ms" "$1" "$2" "$3"
fi

# 4) OpenJDK (javac + java)
if command -v javac >/dev/null 2>&1 && command -v java >/dev/null 2>&1; then
  cat <<'EOF_JV' > ./_btmp/BenchAll.java
public class BenchAll {
  static int fSum(int n){int s=0;for(int i=1;i<=n;i++)s+=i;return s;}
  static int fDm(int n){int a=0;for(int i=1;i<=n;i++)a+=(i/7)+(i%7);return a;}
  static int fBw(int n){int x=1;for(int i=1;i<=n;i++)x=((x^i)<<1)&0x7FFF;return x;}
  public static void main(String[] args){
    long s=0; for(int w=0;w<200;w++) s+=fSum(1000+(w&1))+fDm(500+(w&1))+fBw(1000+(w&1));
    long a=System.currentTimeMillis(); for(int k=0;k<500;k++) s+=fSum(50000+(k&1)); long b=System.currentTimeMillis();
    long c=System.currentTimeMillis(); for(int k=0;k<100;k++) s+=fDm(10000+(k&1)); long d=System.currentTimeMillis();
    long e=System.currentTimeMillis(); for(int k=0;k<200;k++) s+=fBw(50000+(k&1)); long f=System.currentTimeMillis();
    System.out.printf("%dms %dms %dms %d%n",b-a,d-c,f-e,s);
  }
}
EOF_JV
  t0=$(now_ns); javac ./_btmp/BenchAll.java; t1=$(now_ns)
  set -- $(java -cp ./_btmp BenchAll)
  printf "%-18s | %-11s | %-10s | %-10s | %-10s\n" "OpenJDK java" "$(ms_diff $t0 $t1)ms" "$1" "$2" "$3"
fi

# 5) Node.js / Python3
if command -v node >/dev/null 2>&1; then
  set -- $(node -e 'const ns=()=>Number(process.hrtime.bigint());const fs=n=>{let s=0;for(let i=1;i<=n;i++)s=(s+i)|0;return s};const fd=n=>{let a=0;for(let i=1;i<=n;i++)a=(a+((i/7)|0)+(i%7))|0;return a};const fb=n=>{let x=1;for(let i=1;i<=n;i++)x=((x^i)<<1)&0x7FFF;return x};let r=0;const t0=ns();for(let k=0;k<500;k++)r^=fs(50000);const t1=ns();for(let k=0;k<100;k++)r^=fd(10000);const t2=ns();for(let k=0;k<200;k++)r^=fb(50000);const t3=ns();if(r===999)console.log(r);console.log(((t1-t0)/1e6).toFixed(3)+"ms",((t2-t1)/1e6).toFixed(3)+"ms",((t3-t2)/1e6).toFixed(3)+"ms");')
  printf "%-18s | %-11s | %-10s | %-10s | %-10s\n" "Node.js (V8)" "JIT" "$1" "$2" "$3"
fi
if command -v python3 >/dev/null 2>&1; then
  set -- $(python3 -c 'import time
t0=time.monotonic_ns(); s=sum(range(50001)); t1=time.monotonic_ns()
d=sum((i//7)+(i%7) for i in range(1,10001)); t2=time.monotonic_ns()
x=1
for i in range(1,50001): x=((x^i)<<1)&0x7FFF
t3=time.monotonic_ns()
print(f"{(t1-t0)/1e6:.3f}ms {(t2-t1)/1e6:.3f}ms {(t3-t2)/1e6:.3f}ms")')
  printf "%-18s | %-11s | %-10s | %-10s | %-10s\n" "Python3 (1x)" "interp" "$1" "$2" "$3"
fi
printf "\n"
