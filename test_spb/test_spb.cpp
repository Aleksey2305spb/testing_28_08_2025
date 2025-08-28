/*
Необходимо написать функцию, которая парсит xml-данных и выводит данные на консоль.
Данные содержат команду запроса и ответ к нему.
Первый тег <TcontextCMD> содержит первый запрос, второй – перввый ответ, третий – второй запрос, четвертый – четвертый ответ и т.д.
В теле тега <TcontextCMD> в поле Data содержится полностью команда (байтовая ASCII кодировка). Во вложенных тегах происходит разбор команды.
Список допустимых тегов для рабора команды:
Name : имя поля
    Type:   тип данных
    A - Ascii символы (байтовая ASCII кодировка )
    H - hex данные
    N - десятичные данные
    B - байтовые данные
StorageLen: длина  данных в байтах
На консоль выводятся теги и их значения соответственно.
Теги (и их значения), не входящие в «список допустимых тегов» на консоль не выводятся.
На консоль выводится тег <Commad> и данные после обработки.
*/

/*
    В тестовой программе случаи со сложными и вложными тегами не рассматривались:
    <some_tag option="000">qwerty</some_tag>
    <another_tag> <inside_tag>some_info</inside_tag></another_tag>

    Никакие преобразования целевой функции кроме формата вывода не производились.

    Программа писалась в утилитарном виде без "оберток" и без специализаций класса на хранение/преобразование/вывод данных.
*/




#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <conio.h>
#include <vector>
#include <iomanip>




class Processed_Data {
public:
    Processed_Data() { request_response = 1; data_index = -1; data_type_index = -1; }
    Processed_Data(const bool& rr, const std::string& str) : source(str), request_response(rr){
        preprocesse_data(); 
    }
    ~Processed_Data() { ; }
    std::string source;
    bool request_response;
    int data_index;
    int data_type_index;
    static std::vector <std::string> sub_tag_list;
           std::vector <std::string> sub_tag_list_value;
    static std::vector <std::string> tag_list;
           std::vector <std::string> tag_list_value;
    void preprocesse_data();
    void show_data();
};
std::vector<std::string> Processed_Data::sub_tag_list;
std::vector<std::string> Processed_Data::tag_list;




void Processed_Data::preprocesse_data() { 
    data_index = -1;
    size_t sub_tag_list_pos_start = 0;
    size_t sub_tag_list_pos_end = 0;
    for (int i = 0; i < sub_tag_list.size(); i++) {
        sub_tag_list_value.push_back(""); 
        if (sub_tag_list[i] == "Data") data_index = i;
        if (sub_tag_list[i] == "Type") data_type_index = i;
        sub_tag_list_pos_start = source.find(sub_tag_list[i]) + sub_tag_list[i].size() + 2;
        if (sub_tag_list_pos_start == std::string::npos) continue;
        sub_tag_list_pos_end = source.find("\"", sub_tag_list_pos_start);
        if (sub_tag_list_pos_end == std::string::npos) continue;
        std::string target = source.substr(sub_tag_list_pos_start, sub_tag_list_pos_end - sub_tag_list_pos_start);
        sub_tag_list_value[i] = target;
        //std::cout << sub_tag_list[i] <<"\t" << sub_tag_list_value[i] << std::endl; // TESTING
        //(void)_getch(); // TESTING
    }
    size_t tag_list_pos_start = 0;
    size_t tag_list_pos_end = 0;
    for (int i = 0; i < tag_list.size(); i++) {
        tag_list_value.push_back(""); 
        tag_list_pos_start = source.find("<"+tag_list[i]+">") + tag_list[i].size() + 2;
        if (tag_list_pos_start == std::string::npos) continue;
        tag_list_pos_end = source.find("</" + tag_list[i] + ">", tag_list_pos_start);
        if (tag_list_pos_end == std::string::npos) continue;
        std::string target = source.substr(tag_list_pos_start, tag_list_pos_end - tag_list_pos_start);
        tag_list_value[i] = target;
        //std::cout << tag_list[i] <<"\t" << tag_list_value[i] << std::endl; // TESTING
        //(void)_getch(); // TESTING
    }    
}




void Processed_Data::show_data() { 
    if (request_response == 0) std::cout << "Request:" << std::endl;
    else std::cout << "Response:" << std::endl;
    std::cout << "Command:\t";
    if (data_index == -1) std::cout << "Error :  данные отсутствуют";
    else {
            if (sub_tag_list_value [data_index] == "") std::cout << "Error :  данные отсутствуют";
            else {
                if (data_type_index == -1) { std::cout << sub_tag_list_value[data_index]; } // вывод данных поумолчанию
                else {
                    if (sub_tag_list_value[data_type_index] == "A") {// вывод данных в кодировке ASCII
                        std::cout << sub_tag_list_value[data_index]; 
                    }
                    if (sub_tag_list_value[data_type_index] == "H") { // hex данные
                        std::string& str = sub_tag_list_value[data_index];
                        for (int i = 0; i < str.length(); i++) {
                            std::cout << "0x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(static_cast<unsigned char>(str[i])) << " ";
                        }
                    }
                    if (sub_tag_list_value[data_type_index] == "N") { // десятичные данные
                        std::string& str = sub_tag_list_value[data_index];
                        for (int i = 0; i < str.length(); i++) {
                            std::cout << static_cast<int>(static_cast<unsigned char>(str[i])) << " ";
                        }
                    }
                    if (sub_tag_list_value[data_type_index] == "B") { // байтовые данные
                        std::string& str = sub_tag_list_value[data_index];
                        for (int i = 0; i < str.length(); i++) {
                            unsigned char byte = static_cast<unsigned char>(str[i]);
                            std::cout << static_cast<int>(byte) << " ";
                        }
                    }
                }
            }
    }
    std::cout << std::endl;
    for (int i = 0; i < sub_tag_list.size(); i++) {
        if (sub_tag_list_value[i] != "" && sub_tag_list[i] != "Data") std::cout << sub_tag_list[i] << ": " << sub_tag_list_value[i] << std::endl;
    }
    for (int i = 0; i < tag_list.size(); i++) {
        if (tag_list_value[i] != "") std::cout << tag_list[i] << ": " << tag_list_value[i] << std::endl;
    }
    for (int i = 0; i < 100; i++) {std::cout << "-";}std::cout << std::endl;
 }




bool isOdd(int num) {
    return num % 2 != 0;
}




int main() {
    system("chcp 1251");
    system("cls");
    std::string source;
    std::vector<Processed_Data> message;
    Processed_Data::sub_tag_list = { "Name", "Type", "StorageLen", "Data" };
    Processed_Data::tag_list = { "MsgHdr", "Cmd", "PIN", "PAN", "ErrCode", "PIN_ENCR" };
    //Processed_Data::tag_list.push_back("LastPos"); // TESTING
    // Чтение файла
    std::ifstream file("test.xml");
    if (!file.is_open()) {
        std::cout << "Ошибка: не удалось открыть файл test.xml" << std::endl;
        (void)_getch();
        return 1;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    source = buffer.str();
    file.close();
    // Предварительная подготовка контекста
    std::string open_tag = "<TContextCMD";
    std::string close_tag = "</TContextCMD>";
    size_t start_pos = 0;
    size_t end_pos = 0;
    while (1)
    { 
        start_pos = source.find(open_tag, end_pos);
        if (start_pos == std::string::npos) break;
        end_pos = source.find(close_tag, start_pos);
        if (end_pos == std::string::npos) break;
        std::string target = source.substr(start_pos, end_pos + close_tag.length() - start_pos); 
        message.push_back(Processed_Data{ isOdd(message.size()), target });
        start_pos = end_pos + close_tag.length();
    }
    // Вывод данных на консоль
    for (int i = 0; i < message.size(); i++) message[i].show_data();
    (void)_getch();
    return 0;
}