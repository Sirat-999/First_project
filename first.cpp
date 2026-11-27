#include <iostream>
#include <cstdlib>
using namespace std;

const int INF      = 1000000000;
const int NAME_LEN = 48;
const int DESC_LEN = 64;
const int T_NORMAL = 0;
const int T_SHELTER = 1;
const int T_HOSPITAL = 2;
const int T_FIRE = 3;

const char* typeName(int t) {
    if (t == T_SHELTER)  return "Shelter";
    if (t == T_HOSPITAL) return "Hospital";
    if (t == T_FIRE)     return "Fire Station";
    return "Junction";
}
char lower(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c; }

void strCopy(char* dst, const char* src, int maxLen) {
    int i = 0;
    while (src[i] && i < maxLen - 1) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

bool strEqualOrNot(const char* a, const char* b) {
    int i = 0;
    while (a[i] && b[i]) {
        if (lower(a[i]) != lower(b[i])) return false;
        i++;
    }
    return a[i] == b[i];
}
void readLine(char* buf, int size) {
    if (!cin.getline(buf, size)) {
        if (cin.eof()) { cout << "\nInput ended. Exiting.\n"; exit(0); }
        cin.clear();
        cin.ignore(10000, '\n');
        buf[0] = '\0';
    }
}

int readInt(const char* prompt, int lo, int hi) {
    char buf[64];
    while (true) {
        cout << prompt << " [" << lo << "-" << hi << "]: ";
        readLine(buf, 64);
        int i = 0; bool neg = false, ok = false; long v = 0;
        while (buf[i] == ' ') i++;
        if (buf[i] == '-') { neg = true; i++; }
        while (buf[i] >= '0' && buf[i] <= '9' && v < 1000000000L) {
            v = v * 10 + (buf[i] - '0'); i++; ok = true;
        }
        while (buf[i] == ' ') i++;
        if (ok && buf[i] == '\0') {
            if (neg) v = -v;
            if (v >= lo && v <= hi) return (int)v;
        }
        cout << "  Invalid input, try again.\n";
    }
}

void readName(const char* prompt, char* out, int size) {
    char buf[128];
    while (true) {
        cout << prompt;
        readLine(buf, 128);
        if (buf[0] != '\0') { strCopy(out, buf, size); return; }
        cout << "  Name cannot be empty.\n";
    }
}