#ifndef ADJACENCY_LIST_H
#define ADJACENCY_LIST_H

#include "person_relation_types.h"

// 暂定最多存储 100 个人物。
const int MAX_PEOPLE = 100;

// 边结点：表示“当前人物与另一人物之间的一条联系”。
struct EdgeNode {
    int adjacentIndex = -1;     // 对方在顶点数组中的下标，不是人物 ID。
    Relation relation;         // 两个人物之间的关系资料。
    EdgeNode* next = nullptr;   // 指向当前人物的下一条边。
};

// 顶点结点：保存一个人物，以及这个人物的关系链表入口。
struct VertexNode {
    Person person;                  // 人物资料。
    EdgeNode* firstEdge = nullptr;   // 指向第一条边；没有关系时为空。
};

// 邻接表：用原生数组存人物，用手写链表存人物之间的联系。
struct Graph {
    VertexNode vertices[MAX_PEOPLE];
    int personCount = 0;        // 当前已经存储的人物数量。
    int relationCount = 0;      // 逻辑关系数量，不重复统计两个方向。
};

// 一条逻辑关系用两个边结点表示，方便从任一人物找到对方。
// 两个结点保存相同 relation.id，但 adjacentIndex 和 next 各不相同。
// Relation 中的 A、B 顺序不交换，显示称谓时根据当前人物的 ID 选择。
// 当前为结构定义；自动插入、删除和动态内存管理将在后续实现。

#endif
