#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using SymbolId = int;

struct Card {
    std::vector<SymbolId> symbols;
};

enum class Mode { Small = 1, Medium = 2, Large = 3 };

struct ModeInfo {
    std::string name;
    int n;                 // prime
    int symbolsPerCard;    // k = n + 1
    int totalSymbols;      // S = n^2 + n + 1
    int totalCards;        // same as S
};

ModeInfo getModeInfo(Mode m) {
    int n = 0;
    std::string name;

    switch (m) {
        case Mode::Small:  n = 3; name = "Small";  break;
        case Mode::Medium: n = 5; name = "Medium"; break;
        case Mode::Large:  n = 7; name = "Large";  break;
        default:           n = 3; name = "Small";  break;
    }

    int k = n + 1;
    int S = n*n + n + 1;
    return { name, n, k, S, S };
}

int intersectionCount(Card a, Card b) {
    std::sort(a.symbols.begin(), a.symbols.end());
    std::sort(b.symbols.begin(), b.symbols.end());

    int i = 0, j = 0, count = 0;
    while (i < (int)a.symbols.size() && j < (int)b.symbols.size()) {
        if (a.symbols[i] == b.symbols[j]) { count++; i++; j++; }
        else if (a.symbols[i] < b.symbols[j]) i++;
        else j++;
    }
    return count;
}

bool validateDeck(const std::vector<Card>& deck) {
    if (deck.empty()) return false;
    int k = (int)deck[0].symbols.size();

    for (const auto& c : deck) {
        if ((int)c.symbols.size() != k) return false;
        std::vector<int> tmp = c.symbols;
        std::sort(tmp.begin(), tmp.end());
        if (std::adjacent_find(tmp.begin(), tmp.end()) != tmp.end()) return false;
    }

    // Pairwise intersection must be exactly 1
    for (int i = 0; i < (int)deck.size(); i++) {
        for (int j = i + 1; j < (int)deck.size(); j++) {
            if (intersectionCount(deck[i], deck[j]) != 1) return false;
        }
    }
    return true;
}

// The deck generation is based on the finite projective plane of order n, using the standard construction
// over the finite field ℤₙ for prime n. In this structure, each card corresponds to a line and each symbol
// corresponds to a point, guaranteeing that any two cards share exactly one symbol.
// For more details, see: https://en.wikipedia.org/wiki/Projective_plane#Finite_projective_planes
// AI-generated code based on this concept.
std::vector<Card> generateDeckPrimeN(int n) {
    const int totalSymbols = n*n + n + 1;
    const int k = n + 1;

    auto gridSymbol = [n](int x, int y) -> int {
        return (n + 1) + x * n + y;
    };

    std::vector<Card> deck;
    deck.reserve(totalSymbols);

    {
        Card c;
        c.symbols.reserve(k);
        c.symbols.push_back(0);
        for (int i = 1; i <= n; i++) c.symbols.push_back(i);
        deck.push_back(std::move(c));
    }

    for (int a = 0; a < n; a++) {
        Card c;
        c.symbols.reserve(k);
        c.symbols.push_back(0);
        for (int y = 0; y < n; y++) {
            c.symbols.push_back(gridSymbol(a, y));
        }
        deck.push_back(std::move(c));
    }

    for (int m = 0; m < n; m++) {
        for (int b = 0; b < n; b++) {
            Card c;
            c.symbols.reserve(k);
            c.symbols.push_back(m + 1);
            for (int x = 0; x < n; x++) {
                int y = (m * x + b) % n;
                c.symbols.push_back(gridSymbol(x, y));
            }
            deck.push_back(std::move(c));
        }
    }
    return deck;
}

void printCard(const Card& c) {
    std::cout << "{ ";
    for (int s : c.symbols) std::cout << s << " ";
    std::cout << "}";
}

int main() {
    std::cout << "Choose mode:\n";
    std::cout << "1) Small  (13 pictures, 4 per card)\n";
    std::cout << "2) Medium (31 pictures, 6 per card)\n";
    std::cout << "3) Large  (57 pictures, 8 per card)\n";
    std::cout << "> ";

    int choice;
    std::cin >> choice;

    Mode mode = Mode::Small;
    if (choice == 2) mode = Mode::Medium;
    else if (choice == 3) mode = Mode::Large;

    ModeInfo info = getModeInfo(mode);

    std::cout << "\nGenerating deck for " << info.name << " (n=" << info.n << ")...\n";
    auto deck = generateDeckPrimeN(info.n);

    std::cout << "Deck size: " << deck.size() << " cards\n";
    std::cout << "Symbols/card: " << info.symbolsPerCard << "\n";
    std::cout << "Unique symbols (expected): " << info.totalSymbols << "\n";

    bool ok = validateDeck(deck);
    std::cout << "Validation: " << (ok ? "PASS" : "FAIL") << "\n\n";

    return 0;
}
