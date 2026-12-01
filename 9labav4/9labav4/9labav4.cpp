// 9labav4.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <random>
#include <string>

const int VECTOR_SIZE = 5;
const int N = 6;
const int KEY_F = 3;


/**
 * @brief Выводит значение в поток.
 * @tparam T Тип значения.
 * @param value Значение для вывода.
 */
template <typename T>
void printV(const T& value) {
    std::cout << value;
}

/**
 * @brief Выводит элементы вектора.
 * @tparam T Тип элементов вектора.
 * @param v Вектор для вывода.
 */
template <typename T>
void printV(const std::vector<T>& v) {
    std::cout << "[";
    std::for_each(v.begin(), v.end(), [](const auto& num) {
            std::cout << num << " ";
        });

    std::cout << "]";
}
/**
 * @brief Выводит ключи и значения map.
 * @tparam K Тип ключа.
 * @tparam V Тип значения.
 * @param m Контейнер для вывода.
 */
template <typename K, typename V>
void print(const std::map<K, V>& m) {
    std::for_each(m.begin(), m.end(),[](const auto& pair) {
            std::cout << pair.first << ": ";
            printV(pair.second);
            std::cout << '\n';
        });
}


int main()
{
    std::random_device r;
    std::mt19937 engine(r());
    std::uniform_int_distribution<int> ind(1, 100);
    std::map<int, std::vector<int>> m;

    std::map<int, std::vector<int>> m1{{1, {10, 20, 30}},{2, {40, 50, 60}}};
    std::map<int, double> m2{{1, 3.14},{2, 5.75},{3, 8.25}};
    std::map<std::string, std::string> m3{{"name", "Dasha"},{"subject", "C++"},{"lab", "Lambda"}};

    std::cout << "\nMap 1:\n";
    print(m1);
    std::cout << "\nMap 2:\n";
    print(m2);
    std::cout << "\nMap 3:\n";
    print(m3);


    for (int i = 1; i <= N ; i++) {
        std::vector <int> v;
        for (int j = 0; j < VECTOR_SIZE; j++) {
            v.push_back(ind(engine));

        }
        m[i] = v;
    }

    std::cout << "Before sorting:\n";
    print(m);

   
    //2
/*
    std::for_each(m.begin(), m.end(), [](const auto& pair)
        {
            std::cout << pair.first << "[:";

            std::for_each(pair.second.begin(), pair.second.end(), [](int num) {
                std::cout << num << " ";
                });
            std::cout <<  "]\n";
        });*/

    //3
    std::for_each(m.begin(), m.end(), [](auto& pair)
        {
            std::sort(pair.second.begin(), pair.second.end(), [](int a, int b) {
                return a < b;
                   
                });
        });

    std::cout << "\nAfter sorting:\n";
    print(m);



    //4
    auto it = m.find(KEY_F);//bnth
    if (it != m.end()) {
        auto numberFind = std::find_if(it->second.begin(),it->second.end(),[](int number) {
                return number % 7 == 0;
            });
        if (numberFind != it->second.end()) {
            std::cout << "Found number: " << *numberFind << '\n';
        }
        else {std::cout << "No number :7 == 0 \n";}
    }
    else {std::cout << "Key not found.\n";}
    
    //   усло 1

    std::vector<int> unusual;
    auto collect = [&unusual](const auto& pair) {
        std::for_each(pair.second.begin(), pair.second.end(),[&unusual](int num) {
                if (num >= 80 && num <= 100) {
                    unusual.push_back(num);
                }
            }
        );};
    //2
    std::for_each(m.begin(), m.end(), collect);
    if (unusual.empty()) {
        std::cout << "no num in 80 -100 ";
     }
    else {
        std::for_each(unusual.begin(), unusual.end(), [](int num) {
            std::cout << num << " ";

            });

    }
  






    
   /* for (int i = 0; i < N; i++) {
        std::cout << i << ": \n";
        for (auto& j : m[i]) {

            std::cout << j << ", ";

        }
        std::cout <<'\n';
    }
*/

  
    
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
