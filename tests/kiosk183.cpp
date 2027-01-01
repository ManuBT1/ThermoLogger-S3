#include "kiosk_policy.h"
#include "segments183.h"
#include <cassert>
int main(){
 kiosk::Options defaults;
 for(int i=-1;i<=21;i++)assert(kiosk::permitted(defaults.mask,i)==(i==0||i==1));
 assert(kiosk::permitted(1u<<19,19)&&!kiosk::permitted(~0u,20));
 assert(kiosk::recent(10,604810)&&!kiosk::recent(9,604810)&&!kiosk::recent(604811,604810));
 segment183::Segment a;
 a.sample(600,600,1,1,55,56);a.sample(610,600,1,1,NAN,NAN);
 assert(a.start==600&&a.end==1200&&a.count==1&&a.raw==55&&a.adjusted==56);
 assert(!a.split(620,1,1)&&a.split(621,1,0.5)&&a.split(622,2,1)&&a.split(1200,1,1));
 segment183::Segment b;b.sample(621,600,1,0.5,55,55.5);
 assert(b.end==1200&&b.start==621&&a.adjusted==56&&b.adjusted==55.5);
}
