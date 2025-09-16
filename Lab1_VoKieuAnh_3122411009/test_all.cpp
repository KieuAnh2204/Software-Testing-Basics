#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

/*
====================================================
BÀI TẬP KIỂM THỬ – LAB 1
----------------------------------------------------
MÔ TẢ BÀI TOÁN (III. PRACTICE 1)
- Input: 3 số thực a, b, c
- Output: nghiệm thực của phương trình trùng phương:
          a*x^4 + b*x^2 + c = 0
  + Trả về -1 nếu vô số nghiệm
  + Trả về 0 nếu vô nghiệm
  + Trả về n (số nghiệm thực), lưu nghiệm vào mảng x[]
====================================================
*/

// ===== Các hàm bản lỗi (theo đề) =====
int f1_wrong(int x) {
    if (x > 10)
        return 2 * x;
    else if (x > 0)
        return -x;
    else
        return 2 * x;
}

int f2(int x) {
    if (x < 10)
        return 2 * x;
    else if (x < 2)
        return -x;
    else
        return 2 * x;
}

int f3(int x) {
    if (log(x * x * cos(x)) < 3 * x)
        return 2 * x;
    else
        return 2 * x;
}

int findMax_wrong(int num1, int num2, int num3) {
    int max = 0;
    if ((num1 > num2) && (num1 > num3))
        max = num1;
    if ((num2 > num1) && (num2 > num3))
        max = num2;
    if ((num3 > num1) && (num3 > num2))
        max = num3;
    return max;
}

// ===== Bản sửa đúng =====
int f1_fixed(int x) {
    if (x > 10) return 2 * x;
    else return -x;
}

int findMax_fixed(int num1, int num2, int num3) {
    int maxVal = num1;
    if (num2 > maxVal) maxVal = num2;
    if (num3 > maxVal) maxVal = num3;
    return maxVal;
}

// ===== solveQuartic (từ đề) =====
int solveQuartic(double a, double b, double c, double x[]) {
    if (a == 0 && b == 0 && c == 0) return -1;
    if (a == 0 && b == 0) return 0;
    if (a == 0) {
        double y = -c / b;
        if (y < 0) return 0;
        x[0] = sqrt(y); x[1] = -sqrt(y);
        return 2;
    }
    double delta = b*b - 4*a*c;
    if (delta < 0) return 0;
    double y1 = (-b + sqrt(delta)) / (2*a);
    double y2 = (-b - sqrt(delta)) / (2*a);
    int count = 0;
    if (y1 >= 0) {
        x[count++] = sqrt(y1);
        x[count++] = -sqrt(y1);
    }
    if (y2 >= 0 && y2 != y1) {
        x[count++] = sqrt(y2);
        x[count++] = -sqrt(y2);
    }
    return count;
}

// ===== Test helpers =====
int passed = 0, total = 0;
bool approxEqual(double a, double b, double tol=1e-6) {
    return fabs(a-b) <= tol;
}
void assertEqual(string name, int expected, int actual) {
    total++;
    if (expected == actual) { cout << name << " => PASS\n"; passed++; }
    else { cout << name << " => FAIL (expected " << expected << ", got " << actual << ")\n"; }
}
void assertEqualDoubleVec(string name, int expectedCount, vector<double> expectedRoots,
                          int actualCount, vector<double> actualRoots) {
    total++;
    bool ok = (expectedCount == actualCount);
    if (ok) {
        for (double e: expectedRoots) {
            bool found = false;
            for (double a: actualRoots) if (approxEqual(e,a)) found = true;
            if (!found) { ok = false; break; }
        }
    }
    if (ok) { cout << name << " => PASS\n"; passed++; }
    else {
        cout << name << " => FAIL\nExpected count="<<expectedCount<<" roots:";
        for (auto e: expectedRoots) cout<<" "<<e;
        cout << "\nGot count="<<actualCount<<" roots:";
        for (auto a: actualRoots) cout<<" "<<a;
        cout << "\n";
    }
}

// ===== Main =====
int main() {
    cout << "=== Test f1 (wrong vs fixed) ===\n";
    assertEqual("f1_wrong(11)", 22, f1_wrong(11));
    assertEqual("f1_wrong(5)", -5, f1_wrong(5));
    assertEqual("f1_wrong(-1) should FAIL", 1, f1_wrong(-1));
    assertEqual("f1_fixed(-1)", 1, f1_fixed(-1));

    cout << "\n=== Test f2 (thêm case) ===\n";
    assertEqual("f2(1)", 2, f2(1));     // x<10
    assertEqual("f2(9)", 18, f2(9));    // x<10
    assertEqual("f2(10)", 20, f2(10));  // else
    assertEqual("f2(2)", 4, f2(2));     // x<10
    // Nhánh else-if (x<2) không bao giờ chạy -> unreachable

    cout << "\n=== Test f3 (thêm case) ===\n";
    assertEqual("f3(1)", 2, f3(1));
    assertEqual("f3(5)", 10, f3(5));   // minh họa nhánh else

    cout << "\n=== Test findMax (wrong vs fixed, bổ sung case) ===\n";
    assertEqual("findMax_wrong(3,1,2)", 3, findMax_wrong(3,1,2));
    assertEqual("findMax_wrong(-1,-2,-3) should FAIL", -1, findMax_wrong(-1,-2,-3));
    assertEqual("findMax_wrong(2,2,2) should FAIL", 2, findMax_wrong(2,2,2));
    assertEqual("findMax_wrong(5,7,6)", 7, findMax_wrong(5,7,6)); // thêm test dương khác biệt
    assertEqual("findMax_fixed(-1,-2,-3)", -1, findMax_fixed(-1,-2,-3));
    assertEqual("findMax_fixed(2,2,2)", 2, findMax_fixed(2,2,2));

    cout << "\n=== Test solveQuartic (13 cases) ===\n";
    struct T {double a,b,c; int expCount; vector<double> roots; string name;};
    vector<T> tests = {
        {0,0,0,-1,{},"all_zero"},
        {0,0,1,0,{},"const_nonzero"},
        {0,1,0,2,{0.0},"linear_y_zero"},
        {0,1,-1,2,{1.0,-1.0},"linear_y_one"},
        {1,0,0,2,{0.0},"quad_y_zero"},
        {1,-5,4,4,{2.0,-2.0,1.0,-1.0},"four_roots"},
        {1,2,5,0,{},"delta_neg"},
        {1,2,1,0,{},"delta_zero_y_neg"},
        {1,-2,1,2,{1.0,-1.0},"delta_zero_y_pos"},
        {0,2,1,0,{},"linear_y_neg"},
        {0,2,-8,2,{2.0,-2.0},"linear_y_pos"},
        {1,4,0,2,{0.0},"y_zero_vs_y_neg"},
        {1,-4,4,2,{sqrt(2.0),-sqrt(2.0)},"y_double_pos"}
    };
    for (auto &t: tests) {
        double arr[4]; int n = solveQuartic(t.a,t.b,t.c,arr);
        vector<double> actual; for (int i=0;i<n;i++) actual.push_back(arr[i]);
        assertEqualDoubleVec("solveQuartic "+t.name, t.expCount, t.roots, n, actual);
    }

    cout << "\n=== SUMMARY ===\n" << passed << "/" << total << " tests passed.\n";
    return 0;
}
