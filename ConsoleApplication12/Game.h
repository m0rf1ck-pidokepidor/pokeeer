#pragma once
#include "Deck.h"
#include <vector>
#include <algorithm>
#include <map>
#include <string>
#include <sstream>

enum HandRank
{
    HighCard,
    OnePair,
    TwoPair,
    ThreeOfAKind,
    Straight,
    Flush,
    FullHouse,
    FourOfAKind,
    StraightFlush,
    RoyalFlush
};

struct HandInfo
{
    HandRank rank;
    std::vector<Deck::ValueCard> sortedValues;
};

class Game
{
private:
    Deck* deck;
    Deck::Card* myHand;
    Deck::Card* yourHand;

    int valueToInt(Deck::ValueCard v) const
    {
        return (int)v; 
    }

    void sortCards(Deck::Card* hand, int size, std::vector<Deck::ValueCard>& values) const
    {
        values.clear();
        for (int i = 0; i < size; ++i)
            values.push_back(hand[i].vc);
        std::sort(values.begin(), values.end(), [this](Deck::ValueCard a, Deck::ValueCard b) {
            return valueToInt(a) > valueToInt(b);
            });
    }

    bool isFlush(Deck::Card* hand, int size) const
    {
        Deck::SuitCard suit = hand[0].sc;
        for (int i = 1; i < size; ++i)
            if (hand[i].sc != suit) return false;
        return true;
    }

    bool isStraight(const std::vector<Deck::ValueCard>& values) const
    {
        for (size_t i = 0; i < values.size() - 1; ++i)
        {
            if (valueToInt(values[i]) != valueToInt(values[i + 1]) + 1)
                return false;
        }
        return true;
    }

    HandInfo evaluateHand(Deck::Card* hand, int size) const
    {
        HandInfo info;
        std::vector<Deck::ValueCard> values;
        sortCards(hand, size, values);

        bool flush = isFlush(hand, size);
        bool straight = isStraight(values);

        std::map<Deck::ValueCard, int> counts;
        for (int i = 0; i < size; ++i)
            counts[hand[i].vc]++;

        if (flush && straight)
        {
            if (values[0] == Deck::ace && values[1] == Deck::king && values[2] == Deck::queen && values[3] == Deck::jack && values[4] == Deck::ten)
                info.rank = RoyalFlush;
            else
                info.rank = StraightFlush;
        }
        else if (counts.size() == 2)
        {
            auto it = counts.begin();
            int c1 = it->second;
            ++it;
            int c2 = it->second;
            if (c1 == 4 || c2 == 4)
                info.rank = FourOfAKind;
            else
                info.rank = FullHouse;
        }
        else if (flush)
            info.rank = Flush;
        else if (straight)
            info.rank = Straight;
        else if (counts.size() == 3) 
        {
            bool hasThree = false;
            for (auto& p : counts)
                if (p.second == 3) hasThree = true;
            info.rank = hasThree ? ThreeOfAKind : TwoPair;
        }
        else if (counts.size() == 4) 
            info.rank = OnePair;
        else
            info.rank = HighCard;

        info.sortedValues = values; 
        return info;
    }

    int compareHands(const HandInfo& h1, const HandInfo& h2) const
    {
        if (h1.rank > h2.rank) return 1;
        if (h1.rank < h2.rank) return -1;

        switch (h1.rank)
        {
        case HighCard:
        case Flush:
        case Straight:
        case StraightFlush:
        case RoyalFlush:

            for (size_t i = 0; i < h1.sortedValues.size(); ++i)
            {
                if (valueToInt(h1.sortedValues[i]) > valueToInt(h2.sortedValues[i])) return 1;
                if (valueToInt(h1.sortedValues[i]) < valueToInt(h2.sortedValues[i])) return -1;
            }
            return 0;

        case OnePair:
        {
            auto findPair = [this](const std::vector<Deck::ValueCard>& v) {
                std::map<Deck::ValueCard, int> cnt;
                for (auto val : v) cnt[val]++;
                Deck::ValueCard pairVal;
                std::vector<Deck::ValueCard> kickers;
                for (auto& p : cnt)
                    if (p.second == 2) pairVal = p.first;
                    else kickers.push_back(p.first);
                std::sort(kickers.begin(), kickers.end(), [this](Deck::ValueCard a, Deck::ValueCard b) {
                    return valueToInt(a) > valueToInt(b);
                    });
                return std::make_pair(pairVal, kickers);
                };
            auto p1 = findPair(h1.sortedValues);
            auto p2 = findPair(h2.sortedValues);
            if (valueToInt(p1.first) > valueToInt(p2.first)) return 1;
            if (valueToInt(p1.first) < valueToInt(p2.first)) return -1;
            for (size_t i = 0; i < p1.second.size(); ++i)
            {
                if (valueToInt(p1.second[i]) > valueToInt(p2.second[i])) return 1;
                if (valueToInt(p1.second[i]) < valueToInt(p2.second[i])) return -1;
            }
            return 0;
        }

        case TwoPair:
        {
            auto findTwoPairs = [this](const std::vector<Deck::ValueCard>& v) {
                std::map<Deck::ValueCard, int> cnt;
                for (auto val : v) cnt[val]++;
                std::vector<Deck::ValueCard> pairs;
                Deck::ValueCard kicker;
                for (auto& p : cnt)
                    if (p.second == 2) pairs.push_back(p.first);
                    else kicker = p.first;
                std::sort(pairs.begin(), pairs.end(), [this](Deck::ValueCard a, Deck::ValueCard b) {
                    return valueToInt(a) > valueToInt(b);
                    });
                return std::make_pair(pairs, kicker);
                };
            auto tp1 = findTwoPairs(h1.sortedValues);
            auto tp2 = findTwoPairs(h2.sortedValues);
            if (valueToInt(tp1.first[0]) > valueToInt(tp2.first[0])) return 1;
            if (valueToInt(tp1.first[0]) < valueToInt(tp2.first[0])) return -1;
            if (valueToInt(tp1.first[1]) > valueToInt(tp2.first[1])) return 1;
            if (valueToInt(tp1.first[1]) < valueToInt(tp2.first[1])) return -1;
            if (valueToInt(tp1.second) > valueToInt(tp2.second)) return 1;
            if (valueToInt(tp1.second) < valueToInt(tp2.second)) return -1;
            return 0;
        }

        case ThreeOfAKind:
        {
            auto findThree = [this](const std::vector<Deck::ValueCard>& v) {
                std::map<Deck::ValueCard, int> cnt;
                for (auto val : v) cnt[val]++;
                Deck::ValueCard threeVal;
                std::vector<Deck::ValueCard> kickers;
                for (auto& p : cnt)
                    if (p.second == 3) threeVal = p.first;
                    else kickers.push_back(p.first);
                std::sort(kickers.begin(), kickers.end(), [this](Deck::ValueCard a, Deck::ValueCard b) {
                    return valueToInt(a) > valueToInt(b);
                    });
                return std::make_pair(threeVal, kickers);
                };
            auto t1 = findThree(h1.sortedValues);
            auto t2 = findThree(h2.sortedValues);
            if (valueToInt(t1.first) > valueToInt(t2.first)) return 1;
            if (valueToInt(t1.first) < valueToInt(t2.first)) return -1;
            for (size_t i = 0; i < t1.second.size(); ++i)
            {
                if (valueToInt(t1.second[i]) > valueToInt(t2.second[i])) return 1;
                if (valueToInt(t1.second[i]) < valueToInt(t2.second[i])) return -1;
            }
            return 0;
        }

        case FullHouse:
        {
            auto findFull = [](const std::vector<Deck::ValueCard>& v) {
                std::map<Deck::ValueCard, int> cnt;
                for (auto val : v) cnt[val]++;
                Deck::ValueCard threeVal, pairVal;
                for (auto& p : cnt)
                    if (p.second == 3) threeVal = p.first;
                    else pairVal = p.first;
                return std::make_pair(threeVal, pairVal);
                };
            auto f1 = findFull(h1.sortedValues);
            auto f2 = findFull(h2.sortedValues);
            if (valueToInt(f1.first) > valueToInt(f2.first)) return 1;
            if (valueToInt(f1.first) < valueToInt(f2.first)) return -1;
            if (valueToInt(f1.second) > valueToInt(f2.second)) return 1;
            if (valueToInt(f1.second) < valueToInt(f2.second)) return -1;
            return 0;
        }

        case FourOfAKind:
        {
            auto findFour = [](const std::vector<Deck::ValueCard>& v) {
                std::map<Deck::ValueCard, int> cnt;
                for (auto val : v) cnt[val]++;
                Deck::ValueCard fourVal, kicker;
                for (auto& p : cnt)
                    if (p.second == 4) fourVal = p.first;
                    else kicker = p.first;
                return std::make_pair(fourVal, kicker);
                };
            auto fo1 = findFour(h1.sortedValues);
            auto fo2 = findFour(h2.sortedValues);
            if (valueToInt(fo1.first) > valueToInt(fo2.first)) return 1;
            if (valueToInt(fo1.first) < valueToInt(fo2.first)) return -1;
            if (valueToInt(fo1.second) > valueToInt(fo2.second)) return 1;
            if (valueToInt(fo1.second) < valueToInt(fo2.second)) return -1;
            return 0;
        }

        default:
            return 0;
        }
    }

    void printHandWithIndices(Deck::Card* hand, const std::string& owner) const
    {
        std::cout << owner << " рука:\n";
        for (int i = 0; i < 5; ++i)
        {
            std::cout << i + 1 << ". " << hand[i].ToString() << "\t";
        }
        std::cout << std::endl;
    }

    void replaceCards(Deck::Card* hand, int handSize, const std::vector<int>& indices)
    {
        for (int idx : indices)
        {
            if (idx >= 0 && idx < handSize)
            {
                hand[idx] = deck->DealOne();
            }
        }
    }

    std::string rankToString(HandRank rank) const
    {
        switch (rank)
        {
        case HighCard:      return "старшая карта";
        case OnePair:       return "пара";
        case TwoPair:       return "две пары";
        case ThreeOfAKind:  return "тройка";
        case Straight:      return "стрит";
        case Flush:         return "флеш";
        case FullHouse:     return "фулл-хаус";
        case FourOfAKind:   return "каре";
        case StraightFlush: return "стрит-флеш";
        case RoyalFlush:    return "роял-флеш";
        default:            return "неизвестно";
        }
    }

public:
    Game() : deck(nullptr), myHand(nullptr), yourHand(nullptr) {}

    ~Game()
    {
        delete deck;
        delete[] myHand;
        delete[] yourHand;
    }

    void Start()
    {
        setlocale(LC_ALL, "Russian");

        deck = new Deck();
        deck->Shuffle();

        myHand = deck->Deal();
        yourHand = deck->Deal();

        std::cout << "=== Добро пожаловать в наш покер! ===\n";
        printHandWithIndices(yourHand, "Ваша");

        std::cout << "Какие карты хотите заменить? (введите номера через пробел, 0 - пропустить): ";
        std::string input;
        std::getline(std::cin, input);
        std::vector<int> indices;
        if (input != "0")
        {
            std::istringstream iss(input);
            int num;
            while (iss >> num)
            {
                if (num >= 1 && num <= 5)
                    indices.push_back(num - 1); 
            }
            if (!indices.empty())
            {
                replaceCards(yourHand, 5, indices);
                std::cout << "Карты заменены.\n";
            }
        }

        std::cout << "\n--- Результат ---\n";
        printHandWithIndices(yourHand, "Ваша");
        printHandWithIndices(myHand, "Компьютера");

        HandInfo yourInfo = evaluateHand(yourHand, 5);
        HandInfo myInfo = evaluateHand(myHand, 5);

        std::cout << "\nВаша комбинация: " << rankToString(yourInfo.rank) << "\n";
        std::cout << "Комбинация компьютера: " << rankToString(myInfo.rank) << "\n";

        int cmp = compareHands(yourInfo, myInfo);
        if (cmp > 0)
            std::cout << "\n>>> Поздравляем! Вы выиграли! <<<\n";
        else if (cmp < 0)
            std::cout << "\n>>> Компьютер выиграл. Повезёт в следующий раз! <<<\n";
        else
            std::cout << "\n>>> Ничья! <<<\n";
    }
};
