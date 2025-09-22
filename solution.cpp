#include "tay_nguyen_campaign.h"

////////////////////////////////////////////////////////////////////////
/// STUDENT'S ANSWER BEGINS HERE
/// Complete the following functions
/// DO NOT modify any parameters in the functions.
////////////////////////////////////////////////////////////////////////
namespace Solution {
  const int MAX_LINES = 5;         
  const int MAX_LINE_LENGTH = 100;
  
  // Util constants
  const int WEIGHT_BY_INDEX[17] = {1, 2, 3, 4, 5, 7, 8, 9, 10, 12, 15, 18, 20, 30, 40, 50, 70};
  const string REAL_TARGET[8] = {"","","", "Buon Ma Thuot", "Duc Lap", "Dak Lak", "National Route 21", "National Route 14"};
  
  
  /////////////////////
  //  Util functions
  /////////////////////
  
  void printArray(int arr[], int len) {
    for (int i = 0; i < len; ++i) {
      cerr << arr[i] << " ";
    }
    cerr << endl;
  }
  
  void printArray(char arr[], int len) {
    for (int i = 0; i < len; ++i) {
      cerr << arr[i];
    }
    cerr << endl;
  }
  
  int max(int a, int b, int c) {
    if (a > b && a > c) return a;
    if (b > c) return b;
    return c;
  }
  
  // Ensure value stay within [lower, upper]
  int getValueInLimit(int value, int lower, int upper) {
    if (value <= lower) return lower;
    if (value >= upper) return upper;
    return value;
  }
  
  // For read 1st and 2nd line (Ex: [1,2,3,4])
  bool readArray(char line[], int arr[], int minVal, int maxVal) {
    if (line[0] != '[') return false;
  
    int currentIndex = 0, currentValue = 0;
    for (int i = 1; i < MAX_LINE_LENGTH; ++i) {
      char c = line[i];
  
      if (c == ',' || c == ']') {
        arr[currentIndex++] = getValueInLimit(currentValue, minVal, maxVal);
        currentValue = 0;  
      
        if (c == ']')  return true;
        continue;
      }
  
      if (c < '0' || c > '9') {
        return false;
      }
  
      currentValue = currentValue * 10 + (c - '0');
    }
    return false;
  }
  
  // Return position that right after space character
  int readInt(char line[], int startingPos, int &variable, int minVal, int maxVal) {
    int currentValue = 0;
  
    for (int i = startingPos; i < MAX_LINE_LENGTH; ++i) {
      char c = line[i];
      if (c == ' ' || c == '\0') {
        variable = getValueInLimit(currentValue, minVal, maxVal);
        currentValue = 0;  
  
        return i+1;
      }
      if (c < '0' || c > '9') {
        return -1;
      }
      currentValue = currentValue * 10 + (c - '0');
    }
    return -1;
  }
  
  string caesarCipher(const string &message, int EXP1, int EXP2) {
    int shift = (EXP1 + EXP2) % 26;
    string result = "";
    for (const char c: message) {
      if (c == ' ') {
        result += c;
        continue;
      }
      if (c >= 'a' && c <= 'z') {
        result += ((c - 'a' + shift) % 26) + 'a';
        continue;
      }
      if (c >= 'A' && c <= 'Z') {
        result += ((c - 'A' + shift) % 26) + 'A';
        continue;
      }
      return "INVALID";
    }
    return result;
  }
  
  string reverseString(const string &message) {
    string result = "";
    for (int i = message.length() - 1; i >= 0; --i) {
      result += message[i];
    }
    return result;
  }
  
  string getLowercase(string &str) {
    string result = "";
    for (char c: str) {
      if (c >= 'A' && c <= 'Z') {
        result += 'a' + (c - 'A');
      } else {
        result += c;
      }
    }
    return result;
  }
  
  string decodeId(int id) {
    if (id < 0 || id > 7) return "INVALID";
    if (id >= 0 && id <= 2) return "DECOY";
    return REAL_TARGET[id];
  }
  
  //////////////
  //  Tasking
  //////////////
  
  // Task 0: Read input file
  bool readFile(
      const string &filename,
      int LF1[], int LF2[],
      int &EXP1, int &EXP2,
      int &T1, int &T2, int &E)
  {
    char data[MAX_LINES][MAX_LINE_LENGTH];
    int numLines = 0;
  
    ifstream ifs(filename);
    if (!ifs.is_open())
    {
      return false;
    }
  
    while (numLines < MAX_LINES && ifs.getline(data[numLines], MAX_LINE_LENGTH))
    {
      numLines++;
    }
    ifs.close();
  
    if (numLines < MAX_LINES)
    {
      return false;
    }
  
    bool isValid = true;
  
    // Read LF1
    isValid = isValid && readArray(data[0], LF1, 0, 1000);
    // Read LF2
    isValid = isValid && readArray(data[1], LF2, 0, 1000);
  
    // Read EXP1 and EXP2
    int lastInd = readInt(data[2], 0, EXP1, 0, 600);
    isValid = isValid && lastInd != -1;
  
    lastInd = readInt(data[2], lastInd, EXP2, 0, 600);
    isValid = isValid && lastInd != -1;
  
    // Read T1 and T2
    lastInd = readInt(data[3], 0, T1, 0, 3000);
    isValid = isValid && lastInd != -1;
  
    lastInd = readInt(data[3], lastInd, T2, 0, 3000);
    isValid = isValid && lastInd != -1;
    // Read E
    isValid = isValid && readInt(data[4], 0, E, 0, 99) != -1;
  
    if (!isValid) {
      return false;
    }
  
    #ifdef __LOCAL_RUN
      printArray(LF1, 17);
      printArray(LF2, 17);
      cerr << EXP1 << " " << EXP2 << endl;
      cerr << T1 << " " << T2 << endl;
      cerr << E << endl;
      
      cerr << "TASK 1: " << gatherForces(LF1, LF2) << endl;
      cerr << "TASK 2: " << determineRightTarget("Buon1MaThuot-") << endl;
      cerr << "TASK2.2: " << decodeTarget("Heo Peo", 350, 400) << endl;
      int t1 = T1, t2 = T2;
      cerr << "TASK 3: "; manageLogistics(2800, 3000, EXP1, EXP2, t1, t2, E); cerr << t1 << " " << t2 << endl;
      int supply[5][5] = {
        {150, 200, 180,  90, 110},
        { 70,  80, 120, 140, 160},
        {220, 240, 200, 190, 130},
        {100, 110, 300, 280, 320},
        {170, 210, 260, 230, 290}
    };
      cerr << "TASK 5: " << resupply(1050, supply) << endl;
    #endif //LOCAL_RUN
    
    return true;
  }
  
  // Task 1
  int gatherForces(int LF1[], int LF2[])
  {
    int sumLF1 = 0, sumLF2 = 0;
    for (int i = 0; i < 17; ++i) {
      sumLF1 += LF1[i] * WEIGHT_BY_INDEX[i];
      sumLF2 += LF2[i] * WEIGHT_BY_INDEX[i];
    }
    return sumLF1 + sumLF2;
  }
  
  // Task 2
  string determineRightTarget(const string &target)
  {
    int arr[3] = {-1, -1, -1};
    int currentIndex = 0;
    for (char c: target) {
      if (c >= '0' && c <= '9') {
        if (currentIndex < 3) {
          arr[currentIndex] = c - '0';
        }
        currentIndex++;
      }
    }
  
    int totalNumbers = currentIndex;
    int id = -1;
  
    if (totalNumbers == 1) {
      id = arr[0];
    }
    else if (totalNumbers == 2) {
      id = ((arr[0] + arr[1]) % 5) + 3;
    }
    else if (totalNumbers == 3) {
      id = ((max(arr[0], arr[1], arr[2])) % 5) + 3;
    }
  
    return decodeId(id);
  }
  
  string decodeTarget(const string &message, int EXP1, int EXP2)
  {
    string target = (EXP1 >= 300 && EXP2 >= 300) ? caesarCipher(message, EXP1, EXP2): reverseString(message);
    string lowercasedTarget = getLowercase(target);
    for (int i = 3; i < 8; ++i) {
      string realTarget = REAL_TARGET[i];
      if (lowercasedTarget == getLowercase(realTarget)) {
        return realTarget;
      }
    }
    return "INVALID";
  }
  
  // Task 3
  void manageLogistics(int LF1, int LF2, int EXP1, int EXP2, int &T1, int &T2, int E)
  {
    if (E >= 60 && E <= 99) return;
    if (E == 0) {
      // Avoid Division by zero
      if (LF1 + LF2 == 0) return;
      int delT1 = round((float) ((((LF1)/(LF1 + LF2)) * (T1 + T2)) * (1 + ((EXP1 - EXP2) / 100))) );
      int delT2 = (T1 + T2) - delT1;
      T1 -= delT1;
      T2 -= delT2;
    }
    else if (E >= 1 && E <= 9) {
      T1 -= round((float) (E * 0.01) * T1);
      T2 -= round((float) (E * 0.005) * T2);
    }
    else if (E >= 10 && E <= 29) {
      int supply = E * 50;
      T1 += supply;
      T2 += supply;
    } else if (E >= 30 && E <= 59) {
      T1 += round((float) (E * 0.005) * T1);
      T2 += round((float) (E * 0.002) * T2);
    }
    T1 = getValueInLimit(T1, 0, 3000);
    T2 = getValueInLimit(T2, 0, 3000);
  }
  
  // Task 4
  int planAttack(int LF1, int LF2, int EXP1, int EXP2, int T1, int T2, int battleField[10][10])
  {
    float S = (LF1 + LF2) + (EXP1 + EXP2)*5 + (T1 + T2)*2;
    for (int i = 0; i < 10; ++i) {
      int isOdd = i & 1;
      for (int j = 0; j < 10; ++j) {
        S -= (battleField[i][j] * 2 + battleField[i][j] * isOdd) / (3 - isOdd);
      }
    }
    return round(S);
  }
  
  // Task 5
  int resupply(int shortfall, int supply[5][5])
  {
    int flatten[25];
    for (int i = 0, count = 0; i < 5; ++i) {
      for (int j = 0; j < 5; ++j) {
        flatten[count++] = supply[i][j];
      }
    }
  
    int result = 1e9;
  
    for (int i = 0; i < 25; ++i) {
      for (int j = i + 1; j < 25; ++j) {
        for (int k = j + 1; k < 25; ++k) {
          for (int l = k + 1; l < 25; ++l) {
            for (int m = l + 1; m < 25; ++m) {
              int sum = flatten[i] + flatten[j] + flatten[k] + flatten[l] + flatten[m];
              if (sum >= shortfall && sum < result) {
                #ifdef __LOCAL_RUN
                  cerr << flatten[i] << " "<< flatten[j] << " "<< flatten[k] << " "<< flatten[l] << " "<< flatten[m] << endl;
                #endif
                result = sum;
              }
            }
          }
        }
      }
    }
  
    return result;
  }
  
  ////////////////////////////////////////////////
  /// END OF STUDENT'S ANSWER
  ////////////////////////////////////////////////
  
}
