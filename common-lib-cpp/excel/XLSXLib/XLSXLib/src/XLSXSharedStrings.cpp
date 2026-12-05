#include <iostream>
#include <iomanip>
#include <fstream>

#include "XLSXSharedStrings.hpp"
#include "rapidxml_print_ext.hpp"

namespace td
{

    i32 XLSXSharedStrings::addString(const std::string& strValue)
    {
        // Check if string already exists
        for (i32 i = 0; i < m_strList.size(); i++)
        {
            if (m_strList[i] == strValue)
            {
                ++m_strTrackerList[i];       // increment string use counter
                return i;                    // return string index
            }
        }

        // If string does not exists check if a free slot it is available in m_freeIndexList to be reused

        // Check if m_freeIndexList is not empty
        if (!m_freeIndexList.empty())
        {
            // get last element from the list
            i32 unusedIndex = m_freeIndexList.back();

            // remove it from list
            m_freeIndexList.pop_back();

            // add element in m_strList
            if (unusedIndex >= m_strList.size())
            {
                throw std::runtime_error("Invalid reuse of index in m_freeIndexList");
            }

            m_strList[unusedIndex] = strValue;

            // set string counter value
            m_strTrackerList[unusedIndex] = 1;

            return unusedIndex;
        }

        // If m_freeIndexList does not contains any item, element will be added in the m_strList
        m_strList.push_back(strValue);

        // Add new item index in m_StringTrackerList
        i32 newIndex = static_cast<i32>(m_strList.size() - 1);
        m_strTrackerList[newIndex] = 1;
        return newIndex;
    }

    void XLSXSharedStrings::removeString(i32 strIndex)
    {
        // Check if strIndex is valid
        if ((strIndex < 0) || (strIndex >= static_cast<i32>(m_strList.size())))
        {
            throw std::out_of_range("Invalid index");
        }

        // Decrement string usage counter
        --m_strTrackerList[strIndex];

        // Check if string counter reached zero value
        if (m_strTrackerList[strIndex] == 0)
        {
            // remove element from list
            m_strTrackerList.erase(strIndex);

            // reinitialize string element in string list with empty string
            //m_strList[strIndex].clear();
            m_strList[strIndex] = std::string();

            // add this index in m_freeIndexList
            m_freeIndexList.push_back(strIndex);
        }
    }

    void XLSXSharedStrings::printStringList() const
    {
        std::cout << std::left;     // left justify output

        if (m_strList.empty())
        {
            std::cout << "Shared string list is empty!" << '\n';
        }
        else
        {
            std::cout << "Shared string list: \n";
            std::cout << std::setw(15) << "Index" << std::setw(15) << "Usage Count" << "String Value" << '\n';

            for (const auto& [index, count] : m_strTrackerList)
            {
                std::cout << std::setw(15) << index << std::setw(15) << count << m_strList[index] << '\n';
            }
        }

    }

    void XLSXSharedStrings::dataToXML(std::unique_ptr<rapidxml::xml_document<>>& doc, rapidxml::xml_node<>* parentNode) const
    {
        using namespace rapidxml;

        for (const std::string& strItem : m_strList)
        {
            // Allocate memory for <si> node
            xml_node<>* strItemNode = doc->allocate_node(node_element, "si");

            // Allocate memory for <t> node
            xml_node<>* tNode = doc->allocate_node(node_element, "t");

            // Set <t> node value
            tNode->value(doc->allocate_string(strItem.c_str()));

            // Append <t> node to <si> node
            strItemNode->append_node(tNode);

            // Append <si> node to the parentNode
            parentNode->append_node(strItemNode);
        }
    }

    void XLSXSharedStrings::toXMLFile(const std::filesystem::path& xmlFilePath) const
    {
        using namespace rapidxml;

        std::unique_ptr<xml_document<>> doc = std::make_unique<rapidxml::xml_document<>>();

        // Allocate memory for the XML Document Prologue
        xml_node<>* doctypeNode = doc->allocate_node(node_declaration);
        doctypeNode->append_attribute(doc->allocate_attribute("version", "1.0"));
        doctypeNode->append_attribute(doc->allocate_attribute("encoding", "UTF-8"));
        doc->append_node(doctypeNode);

        // Create the root node
        xml_node<>* root = doc->allocate_node(node_element, "sst");

        // Set attribute for <sst> node
        root->append_attribute(doc->allocate_attribute("xmlns", "http://schemas.openxmlformats.org/spreadsheetml/2006/main"));

        // Get size of string list
        std::string noOfStrItems = std::to_string(m_strList.size());

        // Add attributes to <sst> node
        root->append_attribute(doc->allocate_attribute("count", noOfStrItems.c_str()));
        root->append_attribute(doc->allocate_attribute("uniqueCount", noOfStrItems.c_str()));

        doc->append_node(root);

        this->dataToXML(doc, root);

        std::ofstream xmlFile{ xmlFilePath };

        if (xmlFile.is_open())
        {
            xmlFile << *doc;
            xmlFile.close();
            doc->clear();   // free memory allocated
        }
        else
        {
            doc->clear();   // free memory allocated
            throw std::runtime_error("Failed to open file: " + xmlFilePath.string());
        }
    }
}