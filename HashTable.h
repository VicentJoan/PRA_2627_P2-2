#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h"  // ¡ADAPTA A TU RUTA!

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
	#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h" // ¡ADAPTA A TU RUTA REAL SI ES DISTINTA!

template <typename V>
class HashTable : public Dict<V> {
    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;

    
        int h(std::string key) {
            int sum = 0;
            for (size_t i = 0; i < key.length(); i++) {
                sum += static_cast<unsigned char>(key.at(i));
            }
            return sum % max;
        }

    public:
            HashTable(int size) {
            table = new ListLinked<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

    
        ~HashTable() {
            delete[] table;
        }

    
        int capacity() {
            return max;
        }

    
        V operator[](std::string key) {
            return search(key);
        }

    
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
            out << "==============\n";
            for (int i = 0; i < th.max; i++) {
                out << "== Bucket " << i << " ==\n";
                out << th.table[i] << "\n";
            }
            out << "==============\n";
            return out;
        }

            void insert(std::string key, V value) override {
            int bucket = h(key);
            if (table[bucket].search(TableEntry<V>(key)) != -1) {
                throw std::runtime_error("Key already exists!");
            }
            table[bucket].prepend(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int bucket = h(key);
            int pos = table[bucket].search(TableEntry<V>(key));
            if (pos == -1) {
                throw std::runtime_error("Key not found!");
            }
            return table[bucket].get(pos).value;
        }

        V remove(std::string key) override {
            int bucket = h(key);
            int pos = table[bucket].search(TableEntry<V>(key));
            if (pos == -1) {
                throw std::runtime_error("Key not found!");
            }
            TableEntry<V> removed = table[bucket].remove(pos);
            n--;
            return removed.value;
        }

        int entries() override {
            return n;
        }
};

#endif

    public:
        
        
};

#endif
