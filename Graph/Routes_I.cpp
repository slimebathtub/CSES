#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using Status = pair<ll, ll>;


const ll MAX_N = 1e5+5;
const ll INF = numeric_limits<ll>::max();

class City{
    private:
        vector<Status> neightbors;

    public:
        void push_neightbor(Status neightbor){
            neightbors.push_back(neightbor);
        }
        vector<Status>& return_neightbors(){
            return neightbors;
         }
        void prll_neightbors(){
            for(auto n: neightbors){
                cout << "to " << n.first << " cost " << n.second << endl;
            }
        }

};

class Map{
    private:
        ll city_num;
        ll flight_num;
        /** tbale[City_num]: to city num cost */
        ll cost[MAX_N]= {0};
        /** tbale[City_num]: from what city */
        ll from_city[MAX_N] = {0};
        vector<City> whole_map;

    public:
        Map(ll c_num, ll f_num): city_num(c_num), flight_num(f_num){

            whole_map.resize(c_num+5);

            for(ll i = 0; i <= city_num; i++){
                cost[i] = INF;
            }
        }

        void build_whole_map(){
            for(ll i = 0 ; i < flight_num; i++){
                ll start, end, cost;
                cin >> start >> end >> cost;
                Status new_neightbor(end, cost);
                whole_map[start].push_neightbor(new_neightbor);
            }
        }

        void Dijkstra(){

            auto comp = [](pair<ll, ll> a, pair<ll, ll> b) {
                return a.second > b.second;
            };

            priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, decltype(comp)> next_visit(comp);

            next_visit.push({1, 0});
            cost[1] = 0;

            while(!next_visit.empty()){
                Status new_status = next_visit.top();
                next_visit.pop();
                ll start = new_status.first;
                ll origial_cost = new_status.second;
                // cout << "start: " << start << "; original cost: " << origial_cost << endl;
                
                /** take next neightbor out */
                if (origial_cost != cost[start]) {
                    continue;
                }
                vector<Status>& visited_cehck = whole_map[start].return_neightbors();
                
                for(const auto& n : visited_cehck){
                    ll next = n.first;
                    ll next_cost = n.second;
                    
                    /** replace cost */
                    ll new_total_cost = next_cost + origial_cost;

                    if( new_total_cost < cost[next]){
                        cost[next] = new_total_cost;

                        /** replace from_city */
                        from_city[next] = start;

                        /** push this city llo queue */
                        next_visit.push({next,new_total_cost});
                    } else continue;
                }
                // prll_cost();
            }
        }

        void prll_cost(){
            cout << "Node\tCost\tfrom" << endl;
            for(ll i = 0; i <= city_num; i++){
                cout << i << "\t" << cost[i] << "\t" << from_city[i] << endl;
            }
            cout << endl;
        }

        void prll_map(){
            ll size = whole_map.size();
            for(ll i = 0 ; i <= size ; i++){
                cout << i << ": " << endl;
                whole_map[i].prll_neightbors();
                cout << endl;
            }
        }

        void prll_solution(){
            for(ll i = 1 ; i <= city_num ; i++){
                cout << cost[i] << " ";
            }
        }

};

int main(){
    
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, m;
    cin >> n >> m;
    Map* map = new Map(n,m);
    map->build_whole_map();
    // map->prll_map();
    map->Dijkstra();
    map->prll_solution();


    delete map;

}