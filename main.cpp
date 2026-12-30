// notes taken from learncpp.com
#include <bits/stdc++.h>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// [2.2 Function return values, 12.5 Pass by lvalue reference] đọc một dòng
bool readLine(string& out) {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
    wchar_t buf[1024];
    DWORD n = 0;
    if (!ReadConsoleW(h, buf, 1024, &n, nullptr) || n == 0) return false;
    while (n > 0 && (buf[n - 1] == L'\n' || buf[n - 1] == L'\r')) n--;
    int len = WideCharToMultiByte(CP_UTF8, 0, buf, n, nullptr, 0, nullptr, nullptr);
    out.assign(len, '\0');
    if (len > 0) WideCharToMultiByte(CP_UTF8, 0, buf, n, &out[0], len, nullptr, nullptr);
    return true;
#else
    return static_cast<bool>(getline(cin, out));
#endif
}

// [13.7 Introduction to structs, members, and member selection] một thẻ
struct Card {
    string question;
    string answer;
};

// [28.6 Basic file I/O, 16.2 std::vector, 8.8 while statements] mỗi thẻ 2 dòng
vector<Card> loadCards() {
    vector<Card> cards;
    ifstream file("cards.txt");
    Card c;
    while (getline(file, c.question) && getline(file, c.answer)) {
        cards.push_back(c);
    }
    return cards;
}

// [28.6 Basic file I/O, 16.8 Range-based for loops, 12.6 Pass by const lvalue reference]
void saveCards(const vector<Card>& cards) {
    ofstream file("cards.txt");
    for (const Card& c : cards) {
        file << c.question << "\n" << c.answer << "\n";
    }
}

// [2.3 Void functions, 12.5 Pass by lvalue reference, 8.2 If statements and blocks]
void addCard(vector<Card>& cards) {
    Card c;
    cout << "Câu hỏi: ";
    readLine(c.question);
    cout << "Đáp án: ";
    readLine(c.answer);
    if (c.question.empty() || c.answer.empty()) {
        cout << "Không được để trống!\n";
        return;
    }
    cards.push_back(c);
    saveCards(cards);
    cout << "Đã lưu thẻ.\n";
}

// [8.10 For statements, 16.3 std::vector and the unsigned length and subscript problem]
void showCards(const vector<Card>& cards) {
    if (cards.empty()) cout << "Chưa có thẻ nào.\n";
    for (size_t i = 0; i < cards.size(); i++) {
        cout << i + 1 << ". " << cards[i].question << " -> " << cards[i].answer << "\n";
    }
}

// [5.7 Introduction to std::string] đổi về chữ thường
string toLower(string s) {
#ifdef _WIN32
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), s.size(), nullptr, 0);
    if (n == 0) return s;
    wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), s.size(), &w[0], n);
    CharLowerBuffW(&w[0], n);
    int len = WideCharToMultiByte(CP_UTF8, 0, w.data(), n, nullptr, 0, nullptr, nullptr);
    s.assign(len, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), n, &s[0], len, nullptr, nullptr);
#else
    for (char& ch : s) ch = tolower(static_cast<unsigned char>(ch));
#endif
    return s;
}

// [28.4 Stream classes for strings] tách câu thành các từ
// std::set (tập không trùng)
set<string> getWords(const string& text) {
    string s = toLower(text);
    const string punct = ".,;:!?()[]\"'";
    for (char& ch : s) {
        if (punct.find(ch) != string::npos) ch = ' ';
    }
    istringstream in(s);
    set<string> words;
    string word;
    while (in >> word) words.insert(word);
    return words;
}

// [2.2 Function return values, 6.2 Arithmetic operators] % từ trả lời trúng
int matchPercent(const string& expected, const string& given) {
    set<string> need = getWords(expected), have = getWords(given);
    if (need.empty()) return toLower(expected) == toLower(given) ? 100 : 0;
    int hit = 0;
    for (const string& word : need) hit += have.count(word);
    return hit * 100 / need.size();
}

// [8.8 while statements, 8.11 Break and continue, 16.2 std::vector] ôn và tự chấm
void review(const vector<Card>& cards) {
    if (cards.empty()) {
        cout << "Chưa có thẻ nào.\n";
        return;
    }
    // [8.14 Generating random numbers using Mersenne Twister]
    mt19937 rng(random_device{}());
    vector<int> weight(cards.size(), 2);  // trọng số càng cao càng dễ được bốc
    int last = -1, correct = 0, total = 0;
    string input;
    cout << "Gõ q ở bất kỳ lúc nào để dừng.\n";
    while (true) {
        // [16.2 std::vector] trọng số càng cao càng dễ được bốc
        vector<int> w = weight;
        if (cards.size() > 1 && last >= 0) w[last] = 0;  // không hỏi lại câu vừa hỏi
        discrete_distribution<int> pick(w.begin(), w.end());
        int i = pick(rng);
        cout << "\nHỏi: " << cards[i].question << "\nTrả lời: ";
        if (!readLine(input) || input == "q") break;
        // [6.6 The conditional operator, 4.9 Boolean values]
        int percent = matchPercent(cards[i].answer, input);
        // Đáp án đúng nếu khớp >= 60% (câu dài) hoặc 100% (câu ngắn)
        int needed = getWords(cards[i].answer).size() <= 2 ? 100 : 60;
        bool right = percent >= needed;
        cout << (right ? "ĐÚNG" : "SAI") << " (khớp " << percent << "%)\n";
        cout << "Đáp án: " << cards[i].answer << "\n";
        if (!right) {
            cout << "(Enter để tiếp tục, gõ d nếu bạn thấy mình đúng) ";
            if (!readLine(input)) break;
            right = input == "d";
        }
        // [6.4 Increment/decrement operators, 8.2 If statements and blocks]
        total++;
        if (right) {
            correct++;
            if (weight[i] > 1) weight[i]--;
        } else {
            weight[i] += 3;
        }
        if (input == "q") break;
        last = i;
    }
    cout << "\nKết quả: đúng " << correct << "/" << total << " câu.\n";
}

// [8.8 while statements, 8.2 If statements, 8.11 Break and continue] menu chính
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    vector<Card> cards = loadCards();
    string choice;
    while (true) {
        cout << "\n1. Thêm thẻ  2. Xem thẻ  3. Ôn tập  0. Thoát\nChọn: ";
        if (!readLine(choice) || choice == "0") break;
        if (choice == "1") addCard(cards);
        else if (choice == "2") showCards(cards);
        else if (choice == "3") review(cards);
        else cout << "Chọn 0, 1, 2 hoặc 3 nghen.\n";
    }
}