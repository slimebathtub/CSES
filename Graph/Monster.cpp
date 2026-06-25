#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 1e3+5;
const int INF = 1e9;

struct Character
{
    int x;
    int y;

    Character(int i, int j): y(i), x(j){}
    Character(): x(0), y(0) {}
};


class Labyrinth_Map{

    private:
        int x_axis;
        int y_axis;
        char labyrinth[MAX_N][MAX_N];
        int monster_BFS[MAX_N][MAX_N] = {0};
        int human_BFS[MAX_N][MAX_N] = {0};
        char direction[4] = {'L','R','U','D'};
        int move_direction_x[4] = {-1, 1, 0, 0};
        int move_direction_y[4] = {0, 0, -1, +1};
        char parent_direction[MAX_N][MAX_N];
        vector<char> solution;
        vector<Character> monsters;
        Character player;


    public:
        //　build the map
        Labyrinth_Map(int y_axis, int x_axis){
            this->x_axis = x_axis;
            this->y_axis = y_axis;
            for(int i = 0; i < y_axis; i++){
                for (int j = 0; j < x_axis; j++){
                    char cur_loc = ' ';
                    cin >> cur_loc;
                    if(cur_loc == 'M'){
                        Character monster(i,j);
                        monsters.push_back(monster);
                    } else if (cur_loc == 'A') {
                        player.y = i;
                        player.x = j;
                    }
                    labyrinth[i][j] = cur_loc;
                }
            }
            for(int i = 0; i < y_axis; i++){
                for (int j = 0; j < x_axis; j++){
                    monster_BFS[i][j] = INF;
                }
            }
            for(int i = 0; i < y_axis; i++){
                for (int j = 0; j < x_axis; j++){
                    human_BFS[i][j] = INF;
                }
            }
            human_BFS[player.y][player.x] = 0;
            // all the monster start number is 0
            for(Character m: monsters){
                monster_BFS[m.y][m.x] = 0;
            }
            //print_map();
            // cout << endl;
        }

        // check the boundry
        bool is_boundry(Character c, char Direction){
            if(Direction == 'L'){
                if(c.x-1 < 0 ) return true;
                return labyrinth[c.y][c.x-1] == '#';
            } else if (Direction == 'R'){
                if(c.x+1 >= x_axis ) return true;
                return labyrinth[c.y][c.x+1] == '#';
            } else if (Direction == 'U'){
                if(c.y-1 < 0 ) return true;
                return labyrinth[c.y-1][c.x] == '#';
            } else if (Direction == 'D'){
                if(c.y+1 >= y_axis ) return true;
                return labyrinth[c.y+1][c.x] == '#';
            }
            return false;
        }

        /** 
        bool is_path(Character c, char Direction){
            if(Direction == 'L'){
                if(c.x-1 < 0 ) return false;
                return labyrinth[c.y][c.x-1] == '.';
            } else if (Direction == 'R'){
                if(c.x+1 >= x_axis ) return false;
                return labyrinth[c.y][c.x+1] == '.';
            } else if (Direction == 'U'){
                if(c.y-1 < 0 ) return false;
                return labyrinth[c.y-1][c.x] == '.';
            } else if (Direction == 'D'){
                if(c.y+1 >= y_axis ) return false;
                return labyrinth[c.y+1][c.x] == '.';
            }
            return false;
        }
        */

        bool label_map(queue<Character>* bfs, Character c, bool is_monster){
            if(is_monster){
                for (int i = 0; i < 4; i++){
                    char d = direction[i];
                    if(!is_boundry(c, d)){
                        
                        int current_move_num = monster_BFS[c.y + move_direction_y[i]][c.x + move_direction_x[i]];
                        // cout << "current_move_num: " << current_move_num << endl;
                        int next_move_num = monster_BFS[c.y][c.x]+1;
                        // cout << "next_move_num: " << next_move_num << endl;
                        if(next_move_num < current_move_num){
                            monster_BFS[c.y + move_direction_y[i]][c.x + move_direction_x[i]] = next_move_num;
                            Character new_car;
                            new_car.y = c.y + move_direction_y[i];
                            new_car.x = c.x + move_direction_x[i];
                            bfs->push(new_car);
                        }
                    }
                    else continue;
                }
                return false;
            }

            else if(!is_monster){
                for (int i = 0; i < 4; i++){
                    char d = direction[i];
                    if(!is_boundry(c, d)){
                        int current_move_num = human_BFS[c.y + move_direction_y[i]][c.x + move_direction_x[i]];
                        int next_move_num = human_BFS[c.y][c.x]+1;
                        int monster_move_num = monster_BFS[c.y + move_direction_y[i]][c.x + move_direction_x[i]];

                        if ( next_move_num < current_move_num && next_move_num < monster_move_num ){
                            human_BFS[c.y + move_direction_y[i]][c.x + move_direction_x[i]] = next_move_num;
                            parent_direction[c.y + move_direction_y[i]][c.x + move_direction_x[i]] = d;
                            Character new_car;
                            
                            new_car.y = c.y + move_direction_y[i];
                            new_car.x = c.x + move_direction_x[i];

                            if(check_if_end(new_car.x, new_car.y)){
                                // cout << "IS END" << endl;
                                trace_back(new_car.x, new_car.y);
                                return true;
                            } else {
                                bfs->push(new_car);
                            }
                            
                        }
                        
                    }
                    else continue;
                }
                return false;
            }
        }

        /** 
        void print_map(){
            cout << "monster: " << endl;
            for(int i = 0; i < y_axis; i++){
                for (int j = 0; j < x_axis; j++){
                    cout << monster_BFS[i][j] << "\t";
                }
                cout << endl;   
            }
            cout << endl;
            cout << "charater: " << endl;

            for(int i = 0; i < y_axis; i++){
                for (int j = 0; j < x_axis; j++){
                    cout << human_BFS[i][j] << "\t";
                }
                cout << endl;   
            }

            cout << endl;
            cout << "moving path" << endl;
            for(int i = 0; i < y_axis; i++){
                for (int j = 0; j < x_axis; j++){
                    cout << parent_direction[i][j] << "\t";
                }
                cout << endl;   
            }
        }
        */

        bool check_if_end(int x, int y){
            //cout << "checking!" << endl;
            if(x == x_axis-1){
                return true;
            } else if (x == 0) {
                return true;
            } else if (y == y_axis-1) {
                return true;
            } else if (y == 0) {
                return true;
            }
            return false;
        }

        void trace_back(int x, int y){
            char current_path = parent_direction[y][x];
            while (x != player.x || y != player.y){
                current_path = parent_direction[y][x];
                solution.push_back(current_path);
                if(current_path == 'L'){
                    x = x+1;
                } else if (current_path == 'R'){
                    x = x-1;
                } else if (current_path == 'U'){
                    y = y+1;
                } else if (current_path == 'D'){
                    y = y-1;
                }
            }
        }

        void BFS_monster(){
            queue<Character> bfs_que;
            for(Character m: monsters){
                bfs_que.push(m);
            }

            bool is_monster = true;

            while(!bfs_que.empty()){
                Character cur = bfs_que.front();
                bfs_que.pop();
                
                label_map(&bfs_que, cur, is_monster);
                //print_map();
            }

        }

        void push_in_four_direction(queue<Character>* bfs, Character moved){
            for (int i = 0; i < 4; i++){
                Character car;
                car.x = moved.x + move_direction_x[i];
                car.y = moved.y + move_direction_y[i];
                bfs->push(car);
            }
        }

        bool BFS_character(){
            queue<Character> bfs_que;

            if(check_if_end(player.x, player.y)){
                return true;
            }

            // cout << player.y << " " << player.x << endl;
            bfs_que.push(player);

            bool is_monster = false;

            while(!bfs_que.empty()){
                Character cur = bfs_que.front();
                bfs_que.pop();
                
                
                if(label_map(&bfs_que, cur, is_monster)){
                    return true;
                }
                // print_map();
                // cout << endl << endl;
            }
            return false;
        }

        void print_final(bool result){
            if(!result){
                cout << "NO";
            } else {
                cout << "YES" << endl;
                int size = solution.size();
                cout << size << endl;
                for (int i = size - 1; i >= 0 ; i--){
                    cout << solution[i];
                }
            }
        }
};


int main(){
    // cout << "PROGRAM STARTED" << endl;
    int y, x;
    cin >> y >> x;
    Labyrinth_Map* map = new Labyrinth_Map(y, x);
    map->BFS_monster();
    bool result = map->BFS_character();
    map->print_final(result);

    delete map;
}
