#include <iostream>
#include <vector>

// Обьявление namespace для написания функций без STD::
using namespace std;

struct Skill {

	string name;
	string desc;
	string brach;
	int price;
	int level;
};

vector<Skill> tree;

void InitTree() {

	tree.push_back({"Base_strange","Power_up_strange","Base",1,0});

	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });

	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });
	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });
	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });
	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });

	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });
	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });
	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });
	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });

	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });
	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });
	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });
	tree.push_back({ "Base_strange","Power_up_strange","Base",1,0 });

}

void TreeSystem() {


}

int main()
{
	// Вызова функций
	srand(time(0));
	
}
