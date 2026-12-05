#pragma once
#include "TreeNode.hpp"
#include <unordered_map>
#include <utility>
#include <random>
namespace tdtree
{

	class Tree
	{
		TreeNode* m_root{nullptr};
		std::unordered_map<int, TreeNode*> m_idMap{};

		std::random_device m_rd;
		std::mt19937 m_gen;
		std::uniform_int_distribution<int> m_dis;

		int generateID()
		{
			int genID{};
			do genID = m_dis(m_gen);
			while (!m_idMap.contains(genID));
			return genID;
		}

		int addID(int ID, TreeNode* nodePtr)
		{
			if (m_idMap.contains(ID)) return -1;
			else
			{
				m_idMap[ID] = nodePtr;
				nodePtr->setID(ID);
			}
			return 0;
		}

	public:
		Tree()
			: m_root{ nullptr }, m_gen(m_rd()), m_dis(1, 1'000'000)
		{};

		//adds a new node to the tree. Returns a pair: status and added node unique ID
		std::pair<int, int> addNode(std::string& name, int parentID, int childPos = -1);
		//deletes a node and any children that it might have from the tree
		int deleteNode(int nodeID);
	};
}

std::pair<int, int> tdtree::Tree::addNode(std::string& name, int parentID, int childPos = -1)
{
	int status{};
	TreeNode* nodePtr = new TreeNode();
	int ID = generateID();
	status = addID(ID, nodePtr);

	if (parentID > 0)
	{	//parent is specified

		if (m_idMap.contains(parentID))
		{	//parent ID is valid
			//add current node as a child to the specified parent
			status = m_idMap[parentID]->addChild(nodePtr, childPos);
		}
		else
		{	//parent ID is not valid
			if (status == 0) status = -1;
		}
	}
	else
	{	//parent 0 or negative means root
		if (m_root)
		{	//there is a root => set the root to be the child of this node
			m_root->setParentID(ID);
			//set this node to be the parent of the old root
			status = nodePtr->addChild(nodePtr);
			//this node becames root:
			m_root = nodePtr;
		}
	}
	return std::make_pair(status, ID);
}


int tdtree::Tree::deleteNode(int nodeID)
{
	if (m_idMap.contains(nodeID))
	{	//nodeID is valid
		if (m_idMap[nodeID]->hasChildren())
		{
			//delete recursively all the children
		}
		else
		{	//node has no children

		}
	}
	return 0;
}
