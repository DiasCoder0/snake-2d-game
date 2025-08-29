#include <SFML/Graphics.hpp>
#include <list>

using namespace sf;

int N = 30, M = 20;   // ukuran grid
int size = 16;        // ukuran kotak
int w = size * N;     // lebar window
int h = size * M;     // tinggi window

struct Snake {
    int x, y;
    Snake(int _x, int _y) { x = _x; y = _y; }
};

int main() {
    RenderWindow window(VideoMode(w, h), "Snake Game (C++ + SFML)");

    // Snake disimpan di list
    std::list<Snake> snake;
    snake.push_back(Snake(10, 10));

    int dir = 0; // 0=kanan,1=kiri,2=atas,3=bawah
    int fruitX = rand() % N;
    int fruitY = rand() % M;

    Clock clock;
    float timer = 0, delay = 0.1;

    while (window.isOpen()) {
        float time = clock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;

        // Event handling
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed)
                window.close();
        }

        // Control input
        if (Keyboard::isKeyPressed(Keyboard::Left) && dir != 0) dir = 1;
        if (Keyboard::isKeyPressed(Keyboard::Right) && dir != 1) dir = 0;
        if (Keyboard::isKeyPressed(Keyboard::Up) && dir != 3) dir = 2;
        if (Keyboard::isKeyPressed(Keyboard::Down) && dir != 2) dir = 3;

        // Update game logic
        if (timer > delay) {
            timer = 0;

            // posisi kepala
            int prevX = snake.front().x;
            int prevY = snake.front().y;

            // gerakkan kepala
            if (dir == 0) prevX++;
            if (dir == 1) prevX--;
            if (dir == 2) prevY--;
            if (dir == 3) prevY++;

            // nabrak dinding → reset
            if (prevX < 0 || prevX >= N || prevY < 0 || prevY >= M) {
                snake.clear();
                snake.push_back(Snake(10, 10));
                dir = 0;
                fruitX = rand() % N;
                fruitY = rand() % M;
                continue;
            }

            // tambah kepala baru
            snake.push_front(Snake(prevX, prevY));

            // cek makan buah
            if (prevX == fruitX && prevY == fruitY) {
                fruitX = rand() % N;
                fruitY = rand() % M;
            } else {
                snake.pop_back(); // hapus ekor kalau tidak makan
            }

            // cek tabrak badan
            auto it = snake.begin();
            it++;
            for (; it != snake.end(); it++) {
                if (it->x == prevX && it->y == prevY) {
                    snake.clear();
                    snake.push_back(Snake(10, 10));
                    dir = 0;
                    fruitX = rand() % N;
                    fruitY = rand() % M;
                    break;
                }
            }
        }

        // Rendering
        window.clear();

        // gambar snake
        RectangleShape rect(Vector2f(size - 1, size - 1));
        rect.setFillColor(Color::Green);
        for (auto &s : snake) {
            rect.setPosition(s.x * size, s.y * size);
            window.draw(rect);
        }

        // gambar buah
        rect.setFillColor(Color::Red);
        rect.setPosition(fruitX * size, fruitY * size);
        window.draw(rect);

        window.display();
    }

    return 0;
}
