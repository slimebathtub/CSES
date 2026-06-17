#include <bits/stdc++.h>
#include <algorithm>
using namespace std;

const int MAX_CITY = 10E5;

class City
{
    private: 
        int number;
        vector<int> neighbors;

    public:
        City(): number(0){}

        City(int n): number(n) {}

        int get_city_number(){
            return number;
        }

        void enter_neightbor(int neighbor){
            neighbors.push_back(neighbor);
        }

        void push_neightbor_to (vector<City> visited, stack<City>& path, vector<City> cities){
            cout << "pushing neightbor" << endl;
            for (int i = 0; i < neighbors.size(); i++){
                City city = cities[neighbors[i]];
                cout << "pushing city: " << city.get_city_number() << endl;
                if (find(visited.begin(), visited.end(), city) == visited.end()){
                    path.push(city);
                    cout << path.top().get_city_number() << endl;
                }
            }
            cout << "done with pushing neightbor" << endl;
        }

        bool operator==(const City c) const {
            if(number == c.number) return true;
            else return false;
        }

        /**
        void print_city(){
            if(!neighbors.empty()){
                for (City n : neighbors){
                    cout << n.get_city_number() << " ";
                }
            }
            cout << endl;
        }
        **/
        const vector<int>& get_neighbors() const{
            return neighbors;
        }
        
        void set_up_number(int i){
            number = i;
        }

    
};

struct road
{
    int start = 0;
    int end = 0;
    
    road(vector<City>& cities){
        cin >> start >> end;

        cities[start].enter_neightbor(end);
        cities[end].enter_neightbor(start);

        // cout << "build city between" << start_city.get_city_number() << " " << end_city.get_city_number() << endl;
    }
};

class Map {
    private:
        std::vector<City> cities;
        std::vector<int> visited;
        std::vector<int> in_path;
        std::vector<int> current_path;
        std::vector<int> solution_path;
    
    public:
        Map(int city_num): cities(city_num+1), visited(city_num+1, 0), in_path(city_num+1,0){
            for( int i = 1 ; i<= city_num; i++){
                cities[i].set_up_number(i);
            }
            // cout << "set up map: " << cities.size() << " city" << endl;
        } 
        void build_map(int road_num){
            // cout << road_num << endl;
            for(int i = 0 ; i < road_num; i++){
                road new_road(cities);
                // print_map();
            }
            // cout << "set up road" << endl;
        }

        bool DFS(int node, int parent){
            
            current_path.push_back(node);
            visited[node] = 1;
            in_path[node] = 1;

            const vector<int>& neighbors = cities[node].get_neighbors();

            for(int c : neighbors) {
                if (c == parent){
                    continue;
                }

                if(is_current_path(c)){
                    save_cycle(c);
                    return true;
                }

                if (!is_visited(c)){
                    if(DFS(c, node)) return true;
                }
            }
            current_path.pop_back();
            in_path[node] = 0;
            return false;
        }

        /**
        void for_check(){
            cout << "visited " << visited.size() << " city: ";
            for (City c : visited){
                cout << c.get_city_number();
            }
            cout << endl << "solution_path: ";

            for (City c: solution_path){
                cout << c.get_city_number();
            }
            cout << endl;
        }
        **/

        bool is_current_path(int city){
            return in_path[city] == 1;
        }

        bool is_visited(int city){
            return visited[city] == 1;
        }

        int save_cycle(int city){
            // find start
            bool start = false;
            bool end = false;

            int counter = 0;

            for(int c : current_path){
                if(c == city && start == false){
                    start = true;
                } else if(c == city && start == true){
                    end = true;
                }
                if(start){
                    solution_path.push_back(c);
                    counter++;
                }
                if(end){
                    break;
                }
            }
            solution_path.push_back(city);
            counter++;

            return counter;
        }

        void solution(){
            for(int i = 1; i < cities.size(); i++){
                if (is_visited(i)) continue;

                current_path.clear();
                solution_path.clear();

                bool sol = DFS(i, 0);

                if(sol) break;
            }

            int num = solution_path.size();
            
            if (num == 0){
                cout << "IMPOSSIBLE" << endl;
                return;
            }

            cout << num << endl;
            for(int i = 0 ; i < num; i++){
                cout << solution_path[i] << " ";
            }
            cout << endl;
        }
};

int main(){

    int city_num, road_num;
    cin >> city_num >> road_num;

    Map map(city_num);
    map.build_map(road_num);
    map.solution();
}