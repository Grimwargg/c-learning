#pragma once
#include <list>
#include <iterator>
#include <string>

namespace tdtree
{
	class TreeNode
	{
		int m_ID{};
	public:
		//pointer to the parent
		TreeNode* m_parent{ nullptr };
		//list of children
		std::list<TreeNode*> m_childrens{};
		std::string m_name{};

		TreeNode(int ID = 0)
			: m_ID{ ID } {};

		bool hasID(int ID) const
		{
			return ID == m_ID;
		}

		int addChild(TreeNode* child, int childPos = -1)
		{
			int status{};	//add at the end if pos is negative
			if (childPos < 0) m_childrens.push_back(child);
			//check and throw if pos is not valid
			else if (childPos > m_childrens.size()) status = -1;  
			else 
			{
				auto it = std::next(m_childrens.begin(), childPos);
				//set child's parent to be 'this'
				child->m_parent = this;
				it = m_childrens.insert(it, 1, child);
			}
			return status;
		}

		int removeChildByPos(int childPos)
		{
			int status{};
			//remove last child if pos is negative
			if (childPos < 0) m_childrens.pop_front();
			//check and throw if pos does not exist
			else if (childPos >= m_childrens.size()) status = -1;
			else
			{
				auto it = std::next(m_childrens.begin(), childPos);
				m_childrens.erase(it);
			}
			return status;
		}

		int removeChildById(int ID)
		{
			int status{ 1 };
			for (auto it = m_childrens.begin(); it != m_childrens.end(); ++it)
			{
				if ((*it)->m_ID == ID)
				{
					m_childrens.erase(it);
					status = 0;
					break;
				}
			}
			return status;
		}

		int setID(int ID)
		{
			m_ID = ID;
			return 0;
		}

		int setParentID(int parentID)
		{	
			return m_parent->setID(parentID);
		}

		bool hasChildren() const
		{
			return !m_childrens.empty();
		}
	};
}
