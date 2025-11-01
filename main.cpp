#include <iostream>
#include <string>

using namespace std;

int MAX_Y = 4;
int MAX_X = 4;

struct Coordinate {
    int x = 0;
    int y = 0;
};

enum Lateral {
    LEFT,
    RIGHT
};

enum Direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

class Rover {
    private : Coordinate coordinate;
    private : Direction direction;

    public : Rover(Coordinate coordinate_in, Direction direction_in) {
        this->coordinate = coordinate_in;
        this->direction = direction_in;
    }

    public : void Rotate(Lateral lateral) {
        int newDirection = static_cast<int>(this->direction);
        if (lateral == LEFT) {
            newDirection--;
        }
        else if (lateral == RIGHT) {
            newDirection++;
        }
        this->direction = static_cast<Direction>(((newDirection % 4) + 4) % 4);
    }

    public : void Move(int distance) {
        int newY = this->coordinate.y;
        int newX = this->coordinate.x;
        switch (this->direction) {
            case NORTH:
                newY += distance;
                if (newY >= MAX_Y) {
                    return;
                }
                this->coordinate.y = newY;
                break;
            case EAST:
                newX += distance;
                if (newX >= MAX_X) {
                    return;
                }
                this->coordinate.x = newX;
                break;
            case SOUTH:
                newY -= distance;
                if (newY <= 0) {
                    return;
                }
                this->coordinate.y = newY;
                break;
            case WEST:
                newX -= distance;
                if (newX <= 0) {
                    return;
                }
                this->coordinate.x = newX;
                break;
        }
    }
};

const static string HELP = "";

int main() {
    Coordinate coordinate;
    Rover rover(coordinate, NORTH);

    string cmd;

    while (cmd != "q") {
        cout << "Enter your cmd (q to quit):";
        getline(cin, cmd);
        char command = cmd[0];

        switch (command) {
            case 'm':
                rover.Move(1);
                break;
            case 'r':
                rover.Rotate(RIGHT);
                break;
        }
    }

    return 0;
}