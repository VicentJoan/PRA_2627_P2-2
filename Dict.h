#ifndef DICT_H
#define DICT_H

#include <string>

template <typename V>
class Dict {
    public:
        // Destructor virtual para asegurar una destrucción correcta en clases derivadas
        virtual ~Dict() = default;

        // Inserta el par clave->valor. Lanza std::runtime_error si la clave ya existe.
        virtual void insert(std::string key, V value) = 0;

        // Busca la clave. Devuelve el valor asociado o lanza std::runtime_error si no existe.
        virtual V search(std::string key) = 0;

        // Elimina el par clave->valor. Devuelve el valor eliminado o lanza std::runtime_error si no existe.
        virtual V remove(std::string key) = 0;

        // Devuelve el número total de elementos guardados en el diccionario.
        virtual int entries() = 0;
};

#endif
