#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <numeric>  // для std::accumulate
#include <algorithm> // для std::remove_if
#include <windows.h>

using namespace std;

// Класс Track
class Track {
public:
    string title;
    int duration;  // длительность в секундах
    string artist;
    string genre;

    Track(const string& t, int d, const string& a, const string& g)
        : title(t), duration(d), artist(a), genre(g) {}
};

int main() {
    // Переключаем ввод и вывод консоли на CP1251 (кириллица)
    SetConsoleCP(1251);      // кодировка ввода
    SetConsoleOutputCP(1251); // кодировка вывода
    
    vector<Track> tracks = {
        {"Bohemian Rhapsody", 355, "Queen", "Rock"},
        {"Imagine", 183, "John Lennon", "Pop"},
        {"Stairway to Heaven", 482, "Led Zeppelin", "Rock"},
        {"Billie Jean", 294, "Michael Jackson", "Pop"},
        {"Hotel California", 391, "Eagles", "Rock"},
        {"Like a Rolling Stone", 370, "Bob Dylan", "Folk"},
        {"Smells Like Teen Spirit", 301, "Nirvana", "Grunge"},
        {"Sweet Child O' Mine", 356, "Guns N' Roses", "Rock"},
        {"Thriller", 358, "Michael Jackson", "Pop"},
        {"Purple Haze", 172, "Jimi Hendrix", "Rock"},
        {"Hey Jude", 431, "The Beatles", "Rock"},
        {"I Will Always Love You", 284, "Whitney Houston", "Pop"},
        {"Back in Black", 246, "AC/DC", "Rock"},
        {"Let It Be", 243, "The Beatles", "Rock"},
        {"Bridge Over Troubled Water", 295, "Simon & Garfunkel", "Folk"},
        {"Wonderwall", 291, "Oasis", "Britpop"},
        {"Yesterday", 127, "The Beatles", "Pop"},
        {"Paint It Black", 222, "The Rolling Stones", "Rock"},
        {"Take On Me", 232, "a?ha", "Synth?pop"},
        {"Livin’ on the Edge", 380, "Aerosmith", "Rock"},
        {"All of Me", 285, "John Legend", "R&B"}
    };

    // 2. Вычислить среднюю duration
    double totalDuration = accumulate(tracks.begin(), tracks.end(), 0,
        [](int sum, const Track& t) { return sum + t.duration; });
    double avgDuration = totalDuration / tracks.size();
    cout << "Средняя длительность треков: " << avgDuration << " сек" << endl;

    // 3. Удалить треки короче средней duration
    // Используем erase?remove idiom
    tracks.erase(remove_if(tracks.begin(), tracks.end(),
        [avgDuration](const Track& t) { return t.duration < avgDuration; }),
        tracks.end());

    cout << "После удаления треков короче средней длительности осталось " << tracks.size() << " треков." << endl;

    // 4. Создать map<string, vector<Track>>: жанр ? треки
    map<string, vector<Track>> genreMap;
    for (const auto& track : tracks) {
        genreMap[track.genre].push_back(track);
    }

    // Вывод содержимого map для проверки
    cout << "\nТреки по жанрам:\n";
    for (const auto& pair : genreMap) {
        cout << "Жанр: " << pair.first << endl;
        for (const auto& track : pair.second) {
            cout << "  - " << track.title << " (" << track.artist << ", " << track.duration << " сек)" << endl;
        }
        cout << endl;
    }
    return 0;
}
