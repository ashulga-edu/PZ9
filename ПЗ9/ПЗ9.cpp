/*Завдання (!)
1. Напишіть програму для знаходження периметра квадрата, якщо задано його площу
2. Напишіть програму для знаходження площі кільця за заданими зовнішнім та внутрішнім радіусами
3. Дано катети прямокутного трикутника. Знайти його периметр. Напишіть програму для здійснення аналізу існування трикутника та знаходження периметра трикутника.
4. З клавіатури уводиться двоцифрове число. Знайти кількість десятків у ньому, кількість одиниць у ньому, суму його цифр, добуток його цифр. Напишіть програму.*/

#define NOMINMAX
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <limits>
#include <cmath>
#include <cctype>
#include <cwctype>
#include <codecvt>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#include <windows.h>
#endif

using std::wstring;
using std::wcout;
using std::wcin;

static inline bool is_space(wchar_t ch) { return ch == L' ' || ch == L'\t' || ch == L'\n' || ch == L'\r' || ch == L'\f' || ch == L'\v'; }
static inline wstring trim(const wstring& s) { size_t a = 0, b = s.size(); while (a < b && is_space(s[a])) ++a; while (b > a && is_space(s[b - 1])) --b; return s.substr(a, b - a); }
static inline wstring tolower_ws(wstring s) { std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) { return (wchar_t)::towlower((wint_t)c); }); return s; }

static wstring utf8_to_wstring(const char* m) {
    if (!m) return L"";
#ifdef _WIN32
    int n = MultiByteToWideChar(CP_UTF8, 0, m, -1, nullptr, 0);
    if (n <= 0) return L"";
    std::wstring ws(n - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, m, -1, &ws[0], n);
    return ws;
#else
    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> conv;
    return conv.from_bytes(m);
#endif
}

static long double parse_real(const wstring& raw) {
    wstring s = trim(raw);
    if (s.empty()) throw std::invalid_argument(u8"порожній ввід");
    for (auto& ch : s) if (ch == L',') ch = L'.';
    bool ok = false;
    long double sign = 1, val = 0, frac = 0, base = 1; int state = 0;
    size_t i = 0;
    if (s[0] == L'+' || s[0] == L'-') { sign = (s[0] == L'-') ? -1 : 1; i = 1; }
    for (; i < s.size(); ++i) {
        wchar_t c = s[i];
        if (::iswdigit((wint_t)c)) {
            int d = c - L'0';
            if (state == 0) { val = val * 10 + d; ok = true; }
            else { base *= 10; frac = frac * 10 + d; ok = true; }
        }
        else if (c == L'.' && state == 0) { state = 1; }
        else if ((c == L'e' || c == L'E')) {
            long double expSign = 1; long long exp = 0; size_t j = i + 1;
            if (j < s.size() && (s[j] == L'+' || s[j] == L'-')) { expSign = (s[j] == L'-') ? -1 : 1; ++j; }
            if (j == s.size()) throw std::invalid_argument(u8"некоректний показник степеня");
            for (; j < s.size(); ++j) { if (!::iswdigit((wint_t)s[j])) throw std::invalid_argument(u8"некоректний формат числа"); exp = exp * 10 + (s[j] - L'0'); }
            long double value = sign * (val + (base > 1 ? frac / base : 0));
            return value * powl(10.0L, expSign * exp);
        }
        else throw std::invalid_argument(u8"некоректний формат числа");
    }
    if (!ok) throw std::invalid_argument(u8"некоректний формат числа");
    return sign * (val + (base > 1 ? frac / base : 0));
}

static long long parse_int_ll(const wstring& raw) {
    wstring s = trim(raw);
    if (s.empty()) throw std::invalid_argument(u8"порожній ввід");
    bool neg = false; size_t i = 0;
    if (s[0] == L'+' || s[0] == L'-') { neg = (s[0] == L'-'); i = 1; if (i == s.size()) throw std::invalid_argument(u8"некоректне ціле число"); }
    long long v = 0;
    for (; i < s.size(); ++i) {
        wchar_t c = s[i];
        if (!::iswdigit((wint_t)c)) throw std::invalid_argument(u8"некоректне ціле число");
        int d = c - L'0';
        if (v > (std::numeric_limits<long long>::max() - d) / 10) throw std::out_of_range(u8"переповнення цілого");
        v = v * 10 + d;
    }
    return neg ? -v : v;
}

static wstring read_line(const wstring& prompt) {
    wcout << prompt;
    wstring s; std::getline(wcin, s);
    if (!wcin.good() && !wcin.eof()) throw std::runtime_error(u8"збій читання вводу");
    return s;
}

class Operation {
protected:
    int id;
    wstring name;
public:
    Operation(int i, wstring n) : id(i), name(std::move(n)) {}
    virtual ~Operation() = default;
    int getId() const { return id; }
    const wstring& getName() const { return name; }
    virtual wstring brief() const = 0;
    virtual wstring details() const = 0;
};

class SquarePerimeterOp : public Operation {
    long double S, p, a;
public:
    SquarePerimeterOp(int i, long double s) : Operation(i, L"Периметр квадрата за площею"), S(s) {
        if (!(std::isfinite((double)S))) throw std::invalid_argument(u8"площа не є скінченним числом");
        if (S <= 0) throw std::invalid_argument(u8"площа має бути > 0");
        a = std::sqrt((long double)S);
        if (!std::isfinite((double)a)) throw std::domain_error(u8"неможливо обчислити сторону");
        p = 4 * a;
        if (!std::isfinite((double)p)) throw std::overflow_error(u8"переповнення при обчисленні периметра");
    }
    wstring brief() const override {
        std::wstringstream ss; ss << L"ID=" << id << L": " << name; return ss.str();
    }
    wstring details() const override {
        std::wstringstream ss; ss << std::fixed << std::setprecision(6);
        ss << L"ID=" << id << L"\nЗадано S=" << S << L"\nСторона a=" << a << L"\nПериметр P=" << p << L"\n";
        return ss.str();
    }
};

class RingAreaOp : public Operation {
    long double R, r, A;
public:
    RingAreaOp(int i, long double R_, long double r_) : Operation(i, L"Площа кільця"), R(R_), r(r_) {
        if (!std::isfinite((double)R) || !std::isfinite((double)r)) throw std::invalid_argument(u8"радіуси не є скінченними числами");
        if (R <= 0) throw std::invalid_argument(u8"зовнішній радіус має бути > 0");
        if (r < 0) throw std::invalid_argument(u8"внутрішній радіус має бути ≥ 0");
        if (R <= r) throw std::invalid_argument(u8"зовнішній радіус має бути більший за внутрішній");
        long double pi = acosl(-1.0L);
        A = pi * (R * R - r * r);
        if (!std::isfinite((double)A)) throw std::overflow_error(u8"переповнення при обчисленні площі");
    }
    wstring brief() const override {
        std::wstringstream ss; ss << L"ID=" << id << L": " << name; return ss.str();
    }
    wstring details() const override {
        std::wstringstream ss; ss << std::fixed << std::setprecision(6);
        ss << L"ID=" << id << L"\nR=" << R << L", r=" << r << L"\nПлоща A=" << A << L"\n";
        return ss.str();
    }
};

class RightTrianglePerimeterOp : public Operation {
    long double a, b, c, p;
public:
    RightTrianglePerimeterOp(int i, long double a_, long double b_) : Operation(i, L"Периметр прямокутного трикутника"), a(a_), b(b_) {
        if (!std::isfinite((double)a) || !std::isfinite((double)b)) throw std::invalid_argument(u8"катети не є скінченними числами");
        if (a <= 0 || b <= 0) throw std::invalid_argument(u8"катети мають бути > 0");
        c = std::hypotl(a, b);
        if (!std::isfinite((double)c)) throw std::overflow_error(u8"переповнення при обчисленні гіпотенузи");
        p = a + b + c;
        if (!std::isfinite((double)p)) throw std::overflow_error(u8"переповнення при обчисленні периметра");
    }
    wstring brief() const override {
        std::wstringstream ss; ss << L"ID=" << id << L": " << name; return ss.str();
    }
    wstring details() const override {
        std::wstringstream ss; ss << std::fixed << std::setprecision(6);
        ss << L"ID=" << id << L"\nКатети a=" << a << L", b=" << b << L"\nГіпотенуза c=" << c << L"\nПериметр P=" << p << L"\n";
        return ss.str();
    }
};

class TwoDigitAnalyzeOp : public Operation {
    long long n, tens, units, sum, prod;
public:
    TwoDigitAnalyzeOp(int i, long long n_) : Operation(i, L"Аналіз двоцифрового числа"), n(n_) {
        if (n < 10 || n>99) throw std::invalid_argument(u8"число має бути в межах 10..99");
        tens = n / 10;
        units = n % 10;
        sum = tens + units;
        prod = tens * units;
    }
    wstring brief() const override {
        std::wstringstream ss; ss << L"ID=" << id << L": " << name; return ss.str();
    }
    wstring details() const override {
        std::wstringstream ss;
        ss << L"ID=" << id << L"\nЧисло n=" << n << L"\nДесятки=" << tens << L"\nОдиниці=" << units << L"\nСума цифр=" << sum << L"\nДобуток цифр=" << prod << L"\n";
        return ss.str();
    }
};

class App {
    std::vector<std::unique_ptr<Operation>> history;
    int nextId = 1;
    void print_menu() {
        wcout << L"\nМеню:\n";
        wcout << L"1) Периметр квадрата за площею\n";
        wcout << L"2) Площа кільця\n";
        wcout << L"3) Периметр прямокутного трикутника\n";
        wcout << L"4) Аналіз двоцифрового числа\n";
        wcout << L"5) Показати всі виконані операції\n";
        wcout << L"6) Пошук операції за ID\n";
        wcout << L"0) Вихід\n";
        wcout << L"Ваш вибір: ";
    }
    void do_case_1() {
        try {
            auto s = read_line(L"Введіть площу S (>0): ");
            long double S = parse_real(s);
            auto op = std::make_unique<SquarePerimeterOp>(nextId++, S);
            wcout << op->details();
            history.emplace_back(std::move(op));
        }
        catch (const std::invalid_argument& e) { wcout << L"Помилка даних: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::domain_error& e) { wcout << L"Помилка обчислень: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::overflow_error& e) { wcout << L"Переповнення: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::exception& e) { wcout << L"Виняток: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (...) { wcout << L"Невідома помилка\n"; }
    }
    void do_case_2() {
        try {
            auto sR = read_line(L"Введіть зовнішній радіус R (>0): ");
            auto sr = read_line(L"Введіть внутрішній радіус r (≥0, r<R): ");
            long double R = parse_real(sR);
            long double r = parse_real(sr);
            auto op = std::make_unique<RingAreaOp>(nextId++, R, r);
            wcout << op->details();
            history.emplace_back(std::move(op));
        }
        catch (const std::invalid_argument& e) { wcout << L"Помилка даних: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::domain_error& e) { wcout << L"Помилка обчислень: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::overflow_error& e) { wcout << L"Переповнення: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::exception& e) { wcout << L"Виняток: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (...) { wcout << L"Невідома помилка\n"; }
    }
    void do_case_3() {
        try {
            auto sa = read_line(L"Введіть катет a (>0): ");
            auto sb = read_line(L"Введіть катет b (>0): ");
            long double a = parse_real(sa);
            long double b = parse_real(sb);
            auto op = std::make_unique<RightTrianglePerimeterOp>(nextId++, a, b);
            wcout << op->details();
            history.emplace_back(std::move(op));
        }
        catch (const std::invalid_argument& e) { wcout << L"Помилка даних: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::domain_error& e) { wcout << L"Помилка обчислень: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::overflow_error& e) { wcout << L"Переповнення: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::exception& e) { wcout << L"Виняток: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (...) { wcout << L"Невідома помилка\n"; }
    }
    void do_case_4() {
        try {
            auto sn = read_line(L"Введіть двоцифрове число 10..99: ");
            long long n = parse_int_ll(sn);
            auto op = std::make_unique<TwoDigitAnalyzeOp>(nextId++, n);
            wcout << op->details();
            history.emplace_back(std::move(op));
        }
        catch (const std::invalid_argument& e) { wcout << L"Помилка даних: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::out_of_range& e) { wcout << L"Вихід за межі: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::exception& e) { wcout << L"Виняток: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (...) { wcout << L"Невідома помилка\n"; }
    }
    void do_case_5() {
        try {
            if (history.empty()) { wcout << L"Історія порожня\n"; return; }
            for (const auto& op : history) wcout << L"ID=" << op->getId() << L" — " << op->getName() << L"\n";
        }
        catch (const std::exception& e) { wcout << L"Виняток: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (...) { wcout << L"Невідома помилка\n"; }
    }
    void do_case_6() {
        try {
            auto sid = read_line(L"Введіть ID: ");
            long long q = parse_int_ll(sid);
            if (q <= 0 || q > std::numeric_limits<int>::max()) throw std::out_of_range(u8"ID поза діапазоном");
            auto it = std::find_if(history.begin(), history.end(), [&](const std::unique_ptr<Operation>& p) { return p->getId() == (int)q; });
            if (it == history.end()) { wcout << L"Запис з таким ID не знайдено\n"; return; }
            wcout << (*it)->details();
        }
        catch (const std::invalid_argument& e) { wcout << L"Помилка даних: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::out_of_range& e) { wcout << L"Вихід за межі: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (const std::exception& e) { wcout << L"Виняток: " << utf8_to_wstring(e.what()) << L"\n"; }
        catch (...) { wcout << L"Невідома помилка\n"; }
    }
public:
    int run() {
        try {
            for (;;) {
                print_menu();
                wstring choice; if (!std::getline(wcin, choice)) return 0;
                choice = trim(choice);
                if (choice == L"0") return 0;
                else if (choice == L"1") do_case_1();
                else if (choice == L"2") do_case_2();
                else if (choice == L"3") do_case_3();
                else if (choice == L"4") do_case_4();
                else if (choice == L"5") do_case_5();
                else if (choice == L"6") do_case_6();
                else wcout << L"Невірний пункт меню\n";
            }
        }
        catch (const std::exception& e) {
            wcout << L"Критична помилка: " << utf8_to_wstring(e.what()) << L"\n";
            return 1;
        }
        catch (...) {
            wcout << L"Невідома критична помилка\n";
            return 2;
        }
    }
};

int main() {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
#endif
    std::locale::global(std::locale(""));
    wcout.setf(std::ios::fixed); wcout << std::setprecision(6);
    App app;
    return app.run();
}
