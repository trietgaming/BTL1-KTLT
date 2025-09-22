#include <bits/stdc++.h>
using namespace std;

// Nhúng mã nguồn của thí sinh và bài giải đúng
#include "tay_nguyen_campaign.h"
#include "solution.cpp"

// Hàm sinh số nguyên ngẫu nhiên trong khoảng [min, max]
int randomInt(int min, int max) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

// Hàm kiểm tra output có giống nhau không
bool compareOutput(stringstream& contestantOut, stringstream& correctOut) {
    string cLine, sLine;
    while (getline(contestantOut, cLine) && getline(correctOut, sLine)) {
        if (cLine != sLine) return false;
    }
    return contestantOut.eof() && correctOut.eof(); // Cả hai stream phải đọc hết
}

string generateTask2String() {
    string res = "";
    int l = randomInt(0, 100);
    int nums = randomInt(0, 6);
    for (int i = 0; i < l; ++i) {
        bool shouldGenInt = randomInt(0,1);
        if (shouldGenInt && i > 0 && res[i-1] < '0' && res[i-1] > '9') {
            res += (char) randomInt('0', '9');
            continue;
        }
        res += (char) (randomInt(randomInt('a', 'z'), randomInt('A', 'Z')));
    }
    return res;
}

int modInverse(int a, int m) {
    int m0 = m, y = 0, x = 1;
    while (a > 1) {
        int q = a / m; // Tính thương
        int t = m;
        m = a % m, a = t;
        t = y;
        y = x - q * y;
        x = t;
    }
    return (x < 0) ? x + m0 : x;
}


string generateTask22String(int EXP1, int EXP2) {
    bool isCaesar = randomInt(0,1);
    bool isMatch = randomInt(0,1);
    const string REAL_TARGET[8] = {"","","", "Buon Ma Thuot", "Duc Lap", "Dak Lak", "National Route 21", "National Route 14"};
    if (isMatch) {
        string target = REAL_TARGET[randomInt(0, 7)];
        if (isCaesar) {
            int shift = (EXP1 + EXP2) % 26;
            for (char &c: target) {
                c = modInverse(c - 'a') - shift + 'a'
            }
            return target;
        }
        for (char &c: target) {
            c = randomInt(0, 1)? _Toupper(c): _Tolower(c);
        }
        return target
    }
    string result;
    mt19937 rng(time(0)); // Khởi tạo bộ sinh số ngẫu nhiên
    uniform_int_distribution<int> dist(0, 51); // Random trong khoảng [0, 51]

    for (int i = 0; i < randomInt(2, 100); i++) {
        int r = dist(rng);
        char c = (r < 26) ? ('A' + r) : ('a' + r - 26); // Chia thành hai nhóm: 'A-Z' và 'a-z'
        result += c;
    }
    return result;
}

int main() {
   for (int T = 0; T < 100; ++T) {
     // Sinh test input
     stringstream testInput;
    
     for (int LF = 0; LF < 2; ++LF) {
         testInput << '[';
         for (int i = 0; i < 16; ++i) {
             testInput << randomInt(0, 1000) << ',';
         }
         testInput << randomInt(0, 1000) << ']';
     }
 
     testInput << randomInt(0, 600) << " " << randomInt(0, 600);
     testInput << randomInt(0, 3000) << " " << randomInt(0,3000);
     testInput << randomInt(0, 99);
 
     // Lưu output của thí sinh và bài giải đúng
     stringstream contestantOut, correctOut;
 
    

     // Gọi hàm solve() từ contestant.cpp và solution.cpp
     int LF1[17], LF2[17], EXP1, EXP2, T1, T2, E;  // Bài làm của thí sinh
     readFile("tnc_tc_01_input", LF1, LF2, EXP1, EXP2, T1, T2, E);
     gatherForces(LF1, LF2);
     determineRightTarget(generateTask2String());
     decodeTarget(generateTask22String(EXP1, EXP2), EXP1, EXP2);

     testInput.clear();
     testInput.seekg(0);
     Solution::readFile("tnc_tc_01_input", LF1, LF2, EXP1, EXP2, T1, T2, E);
     Solution::gatherForces(LF1, LF2);
     Solution::determineRightTarget(generateTask2String());
     Solution::decodeTarget(generateTask22String(EXP1, EXP2), EXP1, EXP2); // Bài giải đúng
 
     // So sánh kết quả
     if (compareOutput(contestantOut, correctOut)) {
         cout << "Accepted" << endl;
     } else {
         cout << "Wrong Answer" << endl;
         cerr << "Expected output:\n" << correctOut.str();
         cerr << "Your output:\n" << contestantOut.str();
     }              
   }

    return 0;
}
