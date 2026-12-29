#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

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

struct Card {
    string question;
    string answer;
};

vector<Card> loadCards() {
    vector<Card> cards;
    ifstream file("cards.txt");
    Card c;
    while (getline(file, c.question) && getline(file, c.answer)) {
        cards.push_back(c);
    }
    return cards;
}

void saveCards(const vector<Card>& cards) {
    ofstream file("cards.txt");
    for (const Card& c : cards) {
        file << c.question << "\n" << c.answer << "\n";
    }
}

void addCard(vector<Card>& cards) {
    Card c;
    cout << "Cau hoi: ";
    readLine(c.question);
    cout << "Dap an: ";
    readLine(c.answer);
    if (c.question.empty() || c.answer.empty()) {
        cout << "Khong duoc de trong!\n";
        return;
    }
    cards.push_back(c);
    saveCards(cards);
    cout << "Da luu the.\n";
}

void showCards(const vector<Card>& cards) {
    if (cards.empty()) cout << "Chua co the nao.\n";
    for (size_t i = 0; i < cards.size(); i++) {
        cout << i + 1 << ". " << cards[i].question << " -> " << cards[i].answer << "\n";
    }
}

void review(const vector<Card>& cards) {
    if (cards.empty()) cout << "Chua co the nao.\n";
    string pause;
    for (const Card& c : cards) {
        cout << "\nHoi: " << c.question << "\n(Nhan Enter de xem dap an)";
        readLine(pause);
        cout << "Dap an: " << c.answer << "\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  
#endif
    vector<Card> cards = loadCards();
    string choice;
    while (true) {
        cout << "\n1. Them the  2. Xem the  3. On tap  0. Thoat\nChon: ";
        if (!readLine(choice) || choice == "0") break;
        if (choice == "1") addCard(cards);
        else if (choice == "2") showCards(cards);
        else if (choice == "3") review(cards);
        else cout << "Chon 0, 1, 2 hoac 3 nghen.\n";
    }
}