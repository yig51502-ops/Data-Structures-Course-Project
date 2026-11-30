//通过可重复调用的函数添加人物和关系，并检查错误、管理内存
#include "adjacency_list.h"
#include <iostream>
#include <new>

// 函数声明放在源文件中，位于 main 前面。
// 根据人物 ID 查找数组下标；找不到时返回 -1。
int findPersonIndex(const Graph& graph, int personId);

// 添加人物或关系；失败原因通过 error 返回。
bool addPerson(Graph& graph, const Person& person, std::string& error);
bool addRelation(Graph& graph, const Relation& relation, std::string& error);

// 打印邻接表。
void printGraph(const Graph& graph);
 
// 释放动态边结点并恢复空图，使用结束后必须调用。
void clearGraph(Graph& graph);

// int main() {
//     Graph graph;
//     std::string error;
//     // 1. 准备人物资料，不再手动操作 vertices 和 personCount。
// Person zhen;
// zhen.id = 10;
// zhen.name = "甄嬛";
// zhen.alias = "嬛嬛、熹贵妃";

// Person mei;
// mei.id = 20;
// mei.name = "沈眉庄";

// Person father;
// father.id = 30;
// father.name = "甄远道";

// // 每个函数会返回是否成功；error 保存失败原因。
// if (!addPerson(graph, zhen, error) ||
//     !addPerson(graph, mei, error) ||
//     !addPerson(graph, father, error)) {
//     std::cout << "添加人物失败：" << error << std::endl;
//     clearGraph(graph);
//     return 1;
// }
    
//     // 第二部分：准备两条逻辑关系。
//     Relation friendship;
//     friendship.id = 101;
//     friendship.personAId = 10;
//     friendship.personBId = 20;
//     friendship.type = ALLIANCE;
//     friendship.labelAB = "至交好友";
//     friendship.labelBA = "至交好友";
//     friendship.story = "甄嬛与沈眉庄自幼相识，入宫后相互扶持。";

//     Relation family;
//     family.id = 102;
//     family.personAId = 30;
//     family.personBId = 10;
//     family.type = FAMILY;
//     family.labelAB = "女儿"; // 甄远道看甄嬛：女儿。
//     family.labelBA = "父亲"; // 甄嬛看甄远道：父亲。
//     family.story = "甄远道是甄嬛的生父。";

//     // 3. 一次调用就会建立双方的边结点，不再手动连接 next。
// if (!addRelation(graph, friendship, error) ||
//     !addRelation(graph, family, error)) {
//     std::cout << "添加关系失败：" << error << std::endl;
//     clearGraph(graph);
//     return 1;
// }

// printGraph(graph);

// // 4. new 创建的边结点必须释放。
// clearGraph(graph);
// return 0;
// }


//封装函数

// ID 不一定等于下标，例如 ID=10 的人物可以放在 vertices[0]。
int findPersonIndex(const Graph& graph, int personId) {
    for (int i = 0; i < graph.personCount; ++i) {
        if (graph.vertices[i].person.id == personId) {
            return i;
        }
    }
    return -1;
}

// 校验人物资料，将新人物存放到数组的第一个空位置。
bool addPerson(Graph& graph, const Person& person, std::string& error) {
    error.clear();

    if (person.id <= 0) {
        error = "人物编号必须大于 0。";
        return false;
    }
    if (person.name.find_first_not_of(" \t\r\n") == std::string::npos) {
        error = "人物姓名不能为空或全为空白。";
        return false;
    }
    if (graph.personCount >= MAX_PEOPLE) {
        error = "人物数量已达到上限。";
        return false;
    }
    if (findPersonIndex(graph, person.id) != -1) {
        error = "人物编号已存在。";
        return false;
    }

    // personCount 既是已有人数，也是本次插入的位置下标。
    const int index = graph.personCount;
    graph.vertices[index].person = person;
    graph.vertices[index].firstEdge = nullptr;
    ++graph.personCount;
    return true;
}

// 先检查关系是否合法，再同时建立 A->B 和 B->A 两个边结点。
bool addRelation(Graph& graph, const Relation& relation, std::string& error) {
    error.clear();

    if (relation.id <= 0) {
        error = "关系编号必须大于 0。";
        return false;
    }
    const int indexA = findPersonIndex(graph, relation.personAId);
    const int indexB = findPersonIndex(graph, relation.personBId);
    if (indexA == -1 || indexB == -1) {
        error = "请先添加关系两端的人物。";
        return false;
    }
    if (indexA == indexB) {
        error = "不能给人物添加与自己的关系。";
        return false;
    }
    if (relation.type < FAMILY || relation.type > SERVICE) {
        error = "请选择有效的关系类型。";
        return false;
    }
    if (relation.labelAB.find_first_not_of(" \t\r\n") == std::string::npos ||
        relation.labelBA.find_first_not_of(" \t\r\n") == std::string::npos) {
        error = "请填写双方称谓。";
        return false;
    }

    // 关系编号在整张图中必须唯一。一个关系虽然存两份，只需发现一次。
    for (int i = 0; i < graph.personCount; ++i) {
        const EdgeNode* edge = graph.vertices[i].firstEdge;
        while (edge != nullptr) {
            if (edge->relation.id == relation.id) {
                error = "关系编号已存在。";
                return false;
            }
            edge = edge->next;
        }
    }

    // 同一对人物允许不同类型的关系，同类型暂时只保留一条。
    const EdgeNode* current = graph.vertices[indexA].firstEdge;
    while (current != nullptr) {
        if (current->adjacentIndex == indexB &&
            current->relation.type == relation.type) {
            error = "这两个人物之间已经存在同类型关系。";
            return false;
        }
        current = current->next;
    }

    EdgeNode* edgeAB = nullptr;
    EdgeNode* edgeBA = nullptr;
    try {
        edgeAB = new EdgeNode;
        edgeBA = new EdgeNode;

        edgeAB->adjacentIndex = indexB;
        edgeAB->relation = relation;

        edgeBA->adjacentIndex = indexA;
        edgeBA->relation = relation; // A、B 顺序保持不变。
    }
    catch (const std::bad_alloc&) {
        // 若第二个结点或字符串分配失败，回收已经创建的结点。
        delete edgeAB;
        delete edgeBA;
        error = "内存不足，添加关系失败。";
        return false;
    }

    // 头插法：新结点的 next 指向原来的表头，再把表头换为新结点。
    // 两个结点都准备好后才挂入图中，避免只添加成功一边。
    edgeAB->next = graph.vertices[indexA].firstEdge;
    graph.vertices[indexA].firstEdge = edgeAB;

    edgeBA->next = graph.vertices[indexB].firstEdge;
    graph.vertices[indexB].firstEdge = edgeBA;

    ++graph.relationCount; // 两个边结点只算一条逻辑关系。
    return true;
}

// 遍历每个人物的边链表，按当前人物的视角选择称谓。
void printGraph(const Graph& graph) {
    std::cout << "人物数：" << graph.personCount
        << "，关系数：" << graph.relationCount << std::endl;

    for (int i = 0; i < graph.personCount; ++i) {
        const Person& current = graph.vertices[i].person;
        std::cout << current.name;
        const EdgeNode* edge = graph.vertices[i].firstEdge;

        while (edge != nullptr) {
            const Person& target = graph.vertices[edge->adjacentIndex].person;
            const Relation& relation = edge->relation;
            const std::string& label = current.id == relation.personAId
                ? relation.labelAB : relation.labelBA;
            std::cout << " -> " << target.name << "（" << label << "）";
            edge = edge->next;
        }
        std::cout << " -> 空" << std::endl;
    }
}

// 先记住下一个结点，再删除当前结点，最后恢复空图状态。
void clearGraph(Graph& graph) {
    for (int i = 0; i < graph.personCount; ++i) {
        EdgeNode* edge = graph.vertices[i].firstEdge;
        while (edge != nullptr) {
            EdgeNode* next = edge->next;
            delete edge;
            edge = next;
        }
        graph.vertices[i].firstEdge = nullptr;
        graph.vertices[i].person = Person();
    }
    graph.personCount = 0;
    graph.relationCount = 0;
}
