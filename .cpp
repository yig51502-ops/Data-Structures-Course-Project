//用邻接表保存三个人物（甄嬛、甄远道、沈眉庄）之间的两条关系，并遍历、打印每个人物的关系
//初步实现功能，但还没有把添加人物、添加关系封装成函数
#include "adjacency_list.h"
#include <iostream>

// 先声明函数，实现放在 main 后面。
void printGraph(const Graph& graph);

int main() {
    Graph graph;

    // 第一部分：把三个人物放进顶点数组。
    // 这里先手动赋值，下一步再封装“添加人物”函数。
    graph.personCount = 3;
    graph.vertices[0].person.id = 10;
    graph.vertices[0].person.name = "甄嬛";
    graph.vertices[1].person.id = 20;
    graph.vertices[1].person.name = "沈眉庄";
    graph.vertices[2].person.id = 30;
    graph.vertices[2].person.name = "甄远道";

    // 第二部分：准备两条逻辑关系。
    Relation friendship;
    friendship.id = 101;
    friendship.personAId = 10;
    friendship.personBId = 20;
    friendship.type = ALLIANCE;
    friendship.labelAB = "至交好友";
    friendship.labelBA = "至交好友";
    friendship.story = "甄嬛与沈眉庄自幼相识，入宫后相互扶持。";

    Relation family;
    family.id = 102;
    family.personAId = 30;
    family.personBId = 10;
    family.type = FAMILY;
    family.labelAB = "女儿"; // 甄远道看甄嬛：女儿。
    family.labelBA = "父亲"; // 甄嬛看甄远道：父亲。
    family.story = "甄远道是甄嬛的生父。";

    // 第三部分：手动建立四个边结点。
    // 两条逻辑关系，各从两个人物的视角保存一次，所以共四个结点。
    // 本例结点是局部变量，和 graph 在同一个 main 中存活，不需要 delete。
    EdgeNode zhenToMei;
    zhenToMei.adjacentIndex = 1;
    zhenToMei.relation = friendship;

    EdgeNode meiToZhen;
    meiToZhen.adjacentIndex = 0;
    meiToZhen.relation = friendship;

    EdgeNode zhenToFather;
    zhenToFather.adjacentIndex = 2;
    zhenToFather.relation = family;

    EdgeNode fatherToZhen;
    fatherToZhen.adjacentIndex = 0;
    fatherToZhen.relation = family;

    // 第四部分：把边结点连接到对应人物的链表上。
    // 甄嬛 -> 沈眉庄 -> 甄远道 -> 空指针。
    graph.vertices[0].firstEdge = &zhenToMei;
    zhenToMei.next = &zhenToFather;

    // 沈眉庄 -> 甄嬛 -> 空指针。
    graph.vertices[1].firstEdge = &meiToZhen;

    // 甄远道 -> 甄嬛 -> 空指针。
    graph.vertices[2].firstEdge = &fatherToZhen;

    graph.relationCount = 2;
    printGraph(graph);
    return 0;
}

// 从每个人物的 firstEdge 开始，沿 next 访问其全部关系。
// 此函数只演示遍历，前提是邻接表按约定正确建立。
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

            // relation 中的 A、B 顺序固定，不随所在链表的方向改变。
            std::string label;
            if (current.id == relation.personAId) {
                label = relation.labelAB;
            }
            else {
                label = relation.labelBA;
            }

            std::cout << " -> " << target.name << "（" << label << "）";
            edge = edge->next;
        }
        std::cout << " -> 空" << std::endl;
    }
}
