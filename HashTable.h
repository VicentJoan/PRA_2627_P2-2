#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <list>
#include "Dict.h"
#include "TableEntry.h"

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
        int max;
        std::list<TableEntry<V>>* table;

        int h(std::string key) {
            int sum = 0;
            for (int i = 0; i < key.length(); i++) {
                sum += int((unsigned char)key.at(i));
            }
            return sum % max;
        }

    public:
        HashTable(int size) {
            table = new std::list<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        ~HashTable() {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        int entries() override {
            return n;
        }

        void insert(std::string key, V value) override {
            int pos = h(key);
            TableEntry<V> entry(key, value);
            for (const auto& item : table[pos]) {
                if (item == entry) {
                    throw std::runtime_error("Key already exists");
                }
            }
            table[pos].push_front(entry);
            n++;
        }

        V search(std::string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            for (const auto& item : table[pos]) {
                if (item == entry) {
                    return item.value;
                }
            }
            throw std::runtime_error("Key not found");
        }

        V remove(std::string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            for (auto it = table[pos].begin(); it != table[pos].end(); ++it) {
                if (*it == entry) {
                    V val = it->value;
                    table[pos].erase(it);
                    n--;
                    return val;
                }
            }
            throw std::runtime_error("Key not found");
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
            out << "==============\n\n";
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==\n\n";
                out << "List => [";
                for (auto it = th.table[i].begin(); it != th.table[i].end(); ++it) {
                    if (it != th.table[i].begin()) out << ", ";
                    out << *it;
                }
                out << "]\n\n";
            }
            out << "==============\n";
            return out;
        }
};

#endif
