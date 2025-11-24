#include "keeper.h"

void readFile();

int main(){
    Keeper trains;
    string choise;

    do{
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Добавить поезд\n";
        cout << "2. Удалить поезд\n";
        cout << "3. Редактировать поезд\n";
        cout << "4. Вывести все хранимые поезда\n";
        cout << "5. Вывести конкретный поезд\n";
        cout << "6. Вывод предложений из файла с заданым количеством слов\n";
        cout << "7. Выход\n";
        cout << "Выбор: ";
        getline(cin, choise);
        if(choise =="1"){
            trains.addElement();
        } 
        else if (choise == "2"){
        string del;
        cout << "Введите номер поезда для удаления: ";
        getline(cin, del);
        trains.pop(stoi(del));
        }
        else if (choise == "3"){
            trains.editElement();
        }
        else if (choise == "4"){
            trains.printAll();
        }
        else if (choise == "5"){
            trains.search()->print();
        }
        else if (choise == "6"){
            readFile();
        }
        else if (choise == "7"){
            cout << "Выход...\n";
        }
        else{
            cout << "Неверный выбор!\n";
        }
        
    } while (choise != "7");
    return 0;
}

void readFile() {
    cout << "Введите названия файла для чтения: ";
    string filename;
    getline(cin, filename);
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Не удалось открыть файл\n";
        return;
    }

    cout << "\nВведите требуемое количество слов в предложении: ";
    string temp;
    int count;
    getline(cin, temp);
    try {
        count = stoi(temp);
    }
    catch (const std::exception& e) {
        cout << "введенные символы не являются числом\n";
        return;
    }

    stringstream ss;
    int sentenceWordCount = 0;
    string word;

    while (file >> word) {
        sentenceWordCount++;
        if (word ==  "-") {
            sentenceWordCount--;
            continue;
        }
        
        if (sentenceWordCount > count) {
            char last = word.back();
            if (last == '.' || last == '!' || last == '?' || last == ':') {
                sentenceWordCount = 0;
                ss.str("");
                ss.clear();
            }
            continue;
        }
        ss << word << ' ';

        char last = word.back();
        if (last == '.' || last == '!' || last == '?' || last == ':') {
            if (sentenceWordCount == count) {
                string outWord;
                while (ss >> outWord) {
                    cout << outWord << " ";
                }
                cout << endl;
            }
            ss.str("");
            ss.clear();
            sentenceWordCount = 0;
        }
    }
}