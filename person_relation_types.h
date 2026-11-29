#ifndef PERSON_RELATION_TYPES_H
#define PERSON_RELATION_TYPES_H

#include <string>

// 人物信息。id 唯一且大于 0，人物之间通过 ID 建立关系。
struct Person {
    int id = 0;                    // 人物编号。
    std::string name;              // 姓名，例如“甄嬛”。
    std::string alias;             // 别名，例如“嬛嬛、熹贵妃”。
    std::string identity;          // 身份，例如“后宫嫔妃”。
    std::string introduction;      // 人物简介。
    std::string avatarPath;        // 头像图片路径，可以为空。
};

// 关系类型。编号固定，便于后续查询、绘图和文件存储。
enum RelationType {
    UNKNOWN = 0,    // 尚未指定。
    FAMILY = 1,     // 亲缘、抚养。
    AFFECTION = 2,  // 感情、婚姻。
    ALLIANCE = 3,   // 结盟、互助。
    OPPOSITION = 4, // 敌对、冲突。
    SERVICE = 5     // 主仆、侍奉。
};

// 两个人物之间的一条关系记录。
struct Relation {
    int id = 0;                    // 关系编号，唯一且大于 0。
    int personAId = 0;             // 人物 A 的编号。
    int personBId = 0;             // 人物 B 的编号。
    RelationType type = UNKNOWN;   // 关系所属类型。
    std::string labelAB;           // A 看 B 的称谓。
    std::string labelBA;           // B 看 A 的称谓。
    std::string story;             // 两人之间的简短故事。
};

// 称谓示例：A 是甄远道、B 是甄嬛，labelAB 为“女儿”，labelBA 为“父亲”。
// 同一对人物可以有多条不同类型的关系，例如“姐妹”和“主仆”。
// 以上是字段约定；唯一性等检查将在后续操作函数中实现。
// 使用 C++11 或更高版本编译，文件编码为 UTF-8。

#endif
