#include <iostream>
#include <map>
#include "translator.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "=== Перевод инфиксного выражения в постфиксную форму ===" << endl;
    cout << "Поддерживаются: + - * / ^ ( ), однобуквенные переменные и числа." << endl;
    cout << "Введите выражение (или пустую строку для выхода):" << endl;

    string line;
    while (true)
    {
        cout << "\n>>> ";
        getline(cin, line);
        if (line.empty()) break;

        try
        {
            string post = TTranslator::infixToPostfix(line);
            cout << "Постфиксная форма: " << post << endl;

            map<char, double> vars;
            for (size_t i = 0; i < line.size(); ++i)
            {
                char c = line[i];
                if (isalpha(static_cast<unsigned char>(c)) && vars.find(c) == vars.end())
                {
                    cout << "Введите значение для '" << c << "': ";
                    double v;
                    cin >> v;
                    vars[c] = v;
                }
            }
            // съесть перевод строки после cin >> v
            cin.ignore(10000, '\n');

            double result = TTranslator::evaluate(post, vars);
            cout << "Результат: " << result << endl;
        }
        catch (const exception& e)
        {
            cerr << "Ошибка: " << e.what() << endl;
        }
    }
    return 0;
}
