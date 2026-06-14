#include <bits/stdc++.h>
#include <vector>
using namespace std;

int n;
vector<node> tree(n+1);

struct edge{
    int node_start = -1;
    int node_end = -1;
};

struct node{
    bool is_leaf = false;
    int affect = 0;
    vector<edge> node_connect;
};

void travel_node_connect(node current_node){
    for(edge i : current_node.node_connect){
        
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    for(int i = 0 ; i < n-1 ; i++){
        int start, end;
        cin >> start >> end;
        edge node_edge;
        node_edge.node_start = start;
        node_edge.node_end = end;
        tree[start].node_connect.push_back(node_edge);
        tree[end].node_connect.push_back(node_edge);
    }

    for(int i = 1 ; i <= n ; i++){
        if(tree[i].node_connect.size() == 1){
            tree[i].is_leaf = true;
        }

        if(tree[i].is_leaf){
            node affected_node;
            if(tree[i].node_connect[0].node_end == i){
                affected_node = tree[tree[i].node_connect[0].node_start];
            } else{
                affected_node = tree[tree[i].node_connect[0].node_end];
            }
            tree[i].affect = affected_node.node_connect.size()-1;
            cout << "node: " << i << endl;
            cout << "affect: " << tree[i].affect << endl;
        }
    }

    

}