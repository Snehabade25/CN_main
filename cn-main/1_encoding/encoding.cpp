#include <algorithm>
#include <iostream>
#include <vector>
#include <string>
using namespace std;

void graph(string name, string bits, vector<int> v) {
    int n = v.size(), w = (n == (int)bits.size() ? 8 : 4);
    vector<string> rows(5, string(n*w, ' '));
    for (int i=0; i<n; i++) {
        int y = 2-2*v[i];
        for (int j=0; j<w; j++) rows[y][i*w+j]='-';
        if (i && v[i]!=v[i-1]) {
            int old = 2-2*v[i-1];
            for (int j=min(y,old); j<=max(y,old); j++)
                rows[j][i*w]=(j==y || j==old)?'+':'|';
        }
    }
    cout << "\n" << name << "\n";
    string labels[]={"+V ","   "," 0 ","   ","-V "};
    for(int i=0;i<5;i++) cout << labels[i] << "| " << rows[i] << '\n';
    cout << "   +" << string(n*w+1,'-') << "\n     ";
    int width=n*w/bits.size();
    for(char b:bits) cout << string(width/2-1,' ') << b << string(width-width/2,' ');
    cout << '\n';
}

int main() {
    string bits;
    cout << "Enter binary data: "; cin >> bits;
    if(bits.empty() || bits.find_first_not_of("01")!=string::npos) return 1;
    vector<int> uni, polar, nrzi, ami, man, diff;
    int level=-1, pulse=-1, d=1;
    for(char b:bits) {
        int x=b-'0';
        uni.push_back(x);
        polar.push_back(x?1:-1);
        if(x) level=-level;
        nrzi.push_back(level);
        if(x) pulse=-pulse;
        ami.push_back(x?pulse:0);
        man.push_back(x?-1:1);
        man.push_back(x?1:-1);
        if(!x) d=-d;
        diff.push_back(d);
        d=-d;
        diff.push_back(d);
    }
    graph("Unipolar NRZ",bits,uni);
    graph("Polar NRZ",bits,polar);
    graph("NRZ-I",bits,nrzi);
    graph("Bipolar AMI",bits,ami);
    graph("Manchester (IEEE)",bits,man);
    graph("Differential Manchester",bits,diff);
}
