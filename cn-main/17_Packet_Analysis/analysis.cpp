#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <iomanip>
#include <string>
using namespace std;
using B = unsigned char;
uint32_t num(const B* p, bool le) {
    uint32_t v=0; for(int i=0;i<4;i++) v=(v<<8)|p[le?3-i:i]; return v;
}
unsigned be16(const B* p) { return (unsigned(p[0])<<8)|p[1]; }
void mac(const B* p) {
    for(int i=0;i<6;i++) { if(i) cout<<":"; cout<<hex<<setw(2)<<setfill('0')<<unsigned(p[i]); }
    cout<<dec<<setfill(' ');
}
void ip(const B* p) { for(int i=0;i<4;i++) { if(i) cout<<'.'; cout<<unsigned(p[i]); } }
int main(int argc,char** argv) {
    ifstream f(argc>1?argv[1]:"capture.pcap",ios::binary);
    B h[24], r[16];
    if(!f.read((char*)h,24)) { cerr<<"Cannot read capture.pcap\n"; return 1; }
    uint32_t magic=num(h,false);
    bool le=magic==0xd4c3b2a1 || magic==0x4d3cb2a1;
    if(!le && magic!=0xa1b2c3d4 && magic!=0xa1b23c4d) { cerr<<"Use classic PCAP, not PCAPNG\n"; return 1; }
    if((num(h+20,le)&0xffff)!=1) { cerr<<"Ethernet capture required\n"; return 1; }
    int count=0;
    while(f.read((char*)r,16)) {
        uint32_t n=num(r+8,le);
        if(n>16*1024*1024) { cerr<<"Invalid packet length\n"; return 1; }
        vector<B> p(n);
        if(!f.read((char*)p.data(),n)) { cerr<<"Truncated capture\n"; return 1; }
        ++count;
        if(n<14) continue;
        cout<<"\nPacket "<<count<<" ("<<n<<" captured bytes)\nEthernet: ";
        mac(p.data()+6); cout<<" -> "; mac(p.data());
        unsigned type=be16(p.data()+12), off=14;
        while(type==0x8100 || type==0x88a8) { if(n<off+4) break; type=be16(p.data()+off+2); off+=4; }
        cout<<"  EtherType: 0x"<<hex<<type<<dec<<'\n';
        if(type!=0x0800 || n<off+20) continue;
        const B* a=p.data()+off;
        unsigned ihl=(a[0]&15)*4, total=be16(a+2);
        if((a[0]>>4)!=4 || ihl<20 || total<ihl || n<off+ihl) continue;
        cout<<"IPv4: "; ip(a+12); cout<<" -> "; ip(a+16);
        cout<<"  TTL: "<<unsigned(a[8])<<"  Protocol: "<<unsigned(a[9])<<"  Header: "<<ihl<<"  Total: "<<total<<'\n';
        if(be16(a+6)&0x1fff) continue; // non-initial fragment
        unsigned avail=min(unsigned(n-off-ihl),total-ihl);
        const B* t=a+ihl;
        if(a[9]==6 && avail>=20) {
            unsigned th=(t[12]>>4)*4;
            if(th<20 || th>avail) continue;
            cout<<"TCP: "<<be16(t)<<" -> "<<be16(t+2)<<"  Seq: "<<num(t+4,false)<<"  Ack: "<<num(t+8,false)<<"  Flags:";
            const char* names[]={" FIN"," SYN"," RST"," PSH"," ACK"," URG"," ECE"," CWR"};
            for(int i=0;i<8;i++) if(t[13]&(1<<i)) cout<<names[i];
            cout<<"  Window: "<<be16(t+14)<<"  Header: "<<th<<'\n';
        } else if(a[9]==17 && avail>=8) {
            cout<<"UDP: "<<be16(t)<<" -> "<<be16(t+2)<<"  Length: "<<be16(t+4)<<"  Checksum: 0x"<<hex<<be16(t+6)<<dec<<'\n';
        }
    }
    cout<<"\nTotal packets read: "<<count<<'\n';
}
