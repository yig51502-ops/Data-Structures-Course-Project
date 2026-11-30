#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <set>
#include <algorithm>
#include <string>

// 引入高怡彤的底层结构头文件
#include "../adjacency_list.h" 

using namespace std;

// 声明高怡彤写在 graph.cpp 里的函数
int findPersonIndex(const Graph& graph, int personId);
bool addPerson(Graph& graph, const Person& person, std::string& error);
bool addRelation(Graph& graph, const Relation& relation, std::string& error);
void clearGraph(Graph& graph);

// ==========================================
// 任务 1：核心算法 BFS 最短联系链
// ==========================================
vector<int> bfsShortestPath(const Graph& g, int startId, int endId) {
    vector<int> pathIds;
    int startIndex = findPersonIndex(g, startId);
    int endIndex = findPersonIndex(g, endId);
    
    if (startIndex == -1 || endIndex == -1) return pathIds;
    if (startIndex == endIndex) return {startId};

    queue<int> q;                
    map<int, int> parent;        
    set<int> visited;            

    q.push(startIndex);
    visited.insert(startIndex);
    parent[startIndex] = -1;

    while (!q.empty()) {
        int curIndex = q.front(); 
        q.pop();
        if (curIndex == endIndex) break; 

        EdgeNode* p = g.vertices[curIndex].firstEdge;
        while (p != nullptr) {
            int nextIndex = p->adjacentIndex; 
            if (visited.count(nextIndex) == 0) {
                visited.insert(nextIndex);
                parent[nextIndex] = curIndex;
                q.push(nextIndex);
            }
            p = p->next; 
        }
    }

    if (visited.count(endIndex) == 0) return pathIds;

    vector<int> pathIndexes;
    for (int v = endIndex; v != -1; v = parent[v]) {
        pathIndexes.push_back(v);
    }
    reverse(pathIndexes.begin(), pathIndexes.end());

    for (int idx : pathIndexes) {
        pathIds.push_back(g.vertices[idx].person.id);
    }
    return pathIds;
}

// ==========================================
// 任务 2：按姓名或别名查找人物
// ==========================================
int findPersonByNameOrAlias(const Graph& g, const string& keyword) {
    for (int i = 0; i < g.personCount; i++) {
        // 如果名字里包含关键字，或者别名里包含关键字
        if (g.vertices[i].person.name.find(keyword) != string::npos || 
            g.vertices[i].person.alias.find(keyword) != string::npos) {
            return g.vertices[i].person.id; // 找到了，返回他的 ID
        }
    }
    return -1; // 没找到返回 -1
}

// 辅助函数：把数字类型变成好听的汉字
string getRelationName(RelationType type) {
    switch (type) {
        case FAMILY: return "亲情";
        case AFFECTION: return "感情";
        case ALLIANCE: return "盟友";
        case OPPOSITION: return "敌对";
        case SERVICE: return "主仆";
        default: return "未知";
    }
}

// ==========================================
// 任务 3：查询某人的直接关系并进行分类统计
// ==========================================
void printDirectRelations(const Graph& g, int personId) {
    int index = findPersonIndex(g, personId);
    if (index == -1) {
        cout << "查无此人！" << endl;
        return;
    }

    string targetName = g.vertices[index].person.name;
    cout << "\n===== 【" << targetName << "】的直接关系查询结果 =====" << endl;

    EdgeNode* p = g.vertices[index].firstEdge;
    if (p == nullptr) {
        cout << "这个人目前没有任何关系（孤家寡人）。" << endl;
        return;
    }

    map<RelationType, int> typeCount;

    while (p != nullptr) {
        string otherName = g.vertices[p->adjacentIndex].person.name;
        RelationType type = p->relation.type;
        
        cout << " -> " << otherName << " (关系：" << getRelationName(type) << ")" << endl;
        typeCount[type]++;
        
        p = p->next;
    }

    cout << "--- 关系分类统计 ---" << endl;
    for (auto const& pair : typeCount) {
        cout << getRelationName(pair.first) << " 数量: " << pair.second << " 个" << endl;
    }
    cout << "==============================\n" << endl;
}

// ==========================================
// 主函数
// ==========================================
int main() {
    Graph g;
    string error;

    // 1. 创建人物数据
    Person zhen = {10, "甄嬛", "嬛嬛", "", "", ""};
    Person jinxi = {20, "槿汐", "槿汐姑姑", "", "", ""};
    Person father = {30, "甄远道", "", "", "", ""};
    Person hua = {40, "华妃", "年世兰", "", "", ""};
    
    addPerson(g, zhen, error);
    addPerson(g, jinxi, error);
    addPerson(g, father, error);
    addPerson(g, hua, error);

    // 2. 创建关系数据
    Relation r1 = {1, 20, 10, SERVICE, "主子", "奴婢", ""}; 
    Relation r2 = {2, 10, 30, FAMILY, "女儿", "父亲", ""};  
    Relation r3 = {3, 10, 40, OPPOSITION, "死对头", "死对头", ""}; 
    
    addRelation(g, r1, error);
    addRelation(g, r2, error);
    addRelation(g, r3, error);

    // ================= 测试功能 =================
    
    cout << "【测试 1：BFS 最短路径】" << endl;
    cout << "槿汐(20) 到 甄远道(30): ";
    vector<int> p1 = bfsShortestPath(g, 20, 30);
    for (int id : p1) cout << id << " ";
    cout << "\n(预期: 20 10 30)\n" << endl;

    cout << "【测试 2：BFS 最短路径】" << endl;
    cout << "槿汐(20) 到 华妃(40): ";
    vector<int> p2 = bfsShortestPath(g, 20, 40);
    for (int id : p2) cout << id << " ";
    cout << "\n(预期: 20 10 40)\n" << endl;

    cout << "【测试 3：按名字找人】" << endl;
    string searchName = "甄嬛";
    int foundId = findPersonByNameOrAlias(g, searchName);
    if (foundId != -1) {
        cout << "找到了！【" << searchName << "】的 ID 是: " << foundId << "\n" << endl;
    } else {
        cout << "没有找到【" << searchName << "】\n" << endl;
    }

    cout << "【测试 4：查询关系与分类统计】" << endl;
    printDirectRelations(g, 10); // 查甄嬛
    printDirectRelations(g, 20); // 查槿汐

    // ================= 测试异常情况（防崩溃） =================
cout << "\n【测试 5：找不存在的人】" << endl;
int errorId = findPersonByNameOrAlias(g, "孙悟空");
if (errorId == -1) {
    cout << "测试成功：查无此人（返回了 -1）" << endl;
}

cout << "\n【测试 6：查不存在的人的关系】" << endl;
printDirectRelations(g, 999); // 999 是一个没有的 ID，看程序会不会崩溃

cout << "\n【测试 7：求两个不存在的人的路径】" << endl;
vector<int> errPath = bfsShortestPath(g, 10, 999); // 甄嬛到不存在的人
if (errPath.empty()) {
    cout << "测试成功：两人无联系或有人不存在，返回空路径" << endl;
}
// =========================================================

    // 清理内存
    clearGraph(g);
    return 0; 
}