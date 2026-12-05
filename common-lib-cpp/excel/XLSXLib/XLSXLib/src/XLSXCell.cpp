#include "XLSXCell.hpp"
#include <iostream>

namespace td
{
    XLSXCell::XLSXCell(const std::string& reference, const std::string& value, bool inlineStr)
        : m_reference{ reference }
        , m_value{ value }
        , m_inlineStr{ inlineStr }
        , m_type{ CellType::string }
    {
        validateCellRef();
    }

    XLSXCell::XLSXCell(const std::string& reference, const char* value, bool inlineStr)
        : XLSXCell(reference, std::string(value), inlineStr)               // delegates to std::string constructor
    {
        validateCellRef();
    }

    XLSXCell::XLSXCell(const std::string& reference, i64 value)
        : m_reference{ reference }
        , m_value{ value }
        , m_type{ CellType::i64 }
    {
        validateCellRef();
    }

    XLSXCell::XLSXCell(const std::string& reference, i32 value)
        : m_reference{ reference }
        , m_value{ static_cast<i64>(value) }
        , m_type{ CellType::i64 }
    {
        validateCellRef();
    }

    XLSXCell::XLSXCell(const std::string& reference, i16 value)
        : m_reference{ reference }
        , m_value{ static_cast<i16>(value) }
        , m_type{ CellType::i64 }
    {
        validateCellRef();
    }

    XLSXCell::XLSXCell(const std::string& reference, i8 value)
        : m_reference{ reference }
        , m_value{ static_cast<i8>(value) }
        , m_type{ CellType::i64 }
    {
        validateCellRef();
    }

    XLSXCell::XLSXCell(const std::string& reference, f64 value)
        : m_reference{ reference }
        , m_value{ value }
        , m_type{ CellType::f64 }
    {
        validateCellRef();
    }

    XLSXCell::XLSXCell(const std::string& reference, bool value)
        : m_reference{ reference }
        , m_value{ value }
        , m_type{ CellType::boolean }
    {
        validateCellRef();
    }

    std::string XLSXCell::getColumnRef() const
    {
        std::string colRef{};

        // get char until a non-alphabetic char is encounter
        for (const char& ch : m_reference)
        {
            if (std::isalpha(static_cast<u8>(ch)))
            {
                colRef += ch;
            }
            else break;
        }

        return colRef;
    }

    CellType XLSXCell::getCellType() const
    {
        return m_type;
    }

    std::string XLSXCell::getCellStrValue() const
    {
        return std::get<std::string>(m_value);
    }

    void XLSXCell::setStrIndex(u32 strIndex)
    {
        m_sharedStrIndex = strIndex;
    }

    u32 XLSXCell::getRowRef() const
    {
        std::string rowRefStr{};

        for (const char& ch : m_reference)
        {
            if (std::isdigit(static_cast<u8>(ch)))
            {
                rowRefStr += ch;
            }
        }

        return static_cast<u8>(std::stoi(rowRefStr));

    }

    void XLSXCell::validateCellRef()
    {
        // Check if m_reference is empty
        if (m_reference.empty())
        {
            throw std::invalid_argument("Cell reference cannot be empty!");
        }

        // Check if m_reference is valid (only letters followed by digits - AA21)

        bool hasLetters = false;
        bool hasDigits = false;
        std::string rowNo{};    // store row number

        for (const char& ch : m_reference)
        {
            if (std::isalpha(std::toupper(static_cast<u8>(ch))))
            {
                // checks if "hasDigits" is set, which means that before this character we received digits
                // it is not allowed to have letters after digits
                if (hasDigits)
                {
                    throw std::invalid_argument("Invalid cell reference '" + m_reference + "': cannot have letters after digits!");
                }

                hasLetters = true;      // set hasLetters flag else
            }
            else if (std::isdigit(static_cast<u8>(ch)))
            {
                // checks if "hasLetters" is not set, which means that before this character we didn't received letters
                // it is not allowed to have digits before letters
                if (!hasLetters)
                {
                    throw std::invalid_argument("Invalid cell reference '" + m_reference + "': letters must precede digits!");
                }

                hasDigits = true;
                rowNo += ch;        // collect row number digits
            }
            else
            {
                throw std::invalid_argument("Invalid cell reference '" + m_reference + "': contains invalid characters!");
            }
        }

        if (!hasDigits)
        {
            throw std::invalid_argument("Invalid cell reference '" + m_reference + "': must contain at least one digit!");
        }

        if (std::stoi(rowNo) <= 0)
        {
            throw std::invalid_argument("Invalid cell reference '" + m_reference + "': row number must be greater than zero!");
        }
    }

    void XLSXCell::appendValueNode(std::unique_ptr<rapidxml::xml_document<>>& doc, xml_node<>* cellNode) const
    {

        if (m_inlineStr) return;        // inline string cell types do not have "v" element

        // Check if cell node has been allocated
        if (cellNode)
        {
            // Allocate memory for the cell value node
            xml_node<>* valueNode = doc->allocate_node(node_element, "v");

            std::string valueAsStr{};

            // Convert element "v" value from i64 to string
            if (m_type == CellType::i64)
            {
                valueAsStr = std::to_string(std::get<i64>(m_value));
            }
            // Convert element "v" value from f64 to string
            else if (m_type == CellType::f64)
            {
                valueAsStr = std::to_string(std::get<f64>(m_value));
            }
            // Convert element "v" value from bool to string
            else if (m_type == CellType::boolean)
            {
                valueAsStr = std::to_string(std::get<bool>(m_value));
            }
            // Get value as string
            else
            {
                // Set value with the corresponding string index from sharedStrings table
                valueAsStr = std::to_string(m_sharedStrIndex);
            }

            // Allocate memory for the valueAsStr in document memory pool
            char* value = doc->allocate_string(valueAsStr.c_str());

            // Set "v" element node value
            valueNode->value(value);

            // Append "v" node to the "c" node
            cellNode->append_node(valueNode);
        }
    }

    void XLSXCell::dataToXML(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const
    {
        // Check if cell type is defined
        if (m_type != CellType::undefined)
        {
            xml_node<>* cellNode{ nullptr };

            // Allocate memory for the cell node
            cellNode = doc->allocate_node(node_element, "c");

            // append "v" node
            appendValueNode(doc, cellNode);

            // Allocate memory for cell reference attribute
            xml_attribute<>* cellRefAttr = doc->allocate_attribute("r");

            // Set "r" attribute value
            cellRefAttr->value(m_reference.c_str());

            // Append "r" attribute to the cell node
            cellNode->append_attribute(cellRefAttr);

            // Allocate memory for cell type attribute
            xml_attribute<>* cellTypeAttr = doc->allocate_attribute("t");

            // Set cellType attribute based on cell type
            if (m_type == CellType::string)
            {
                // Set value as inline string
                if (m_inlineStr)
                {
                    cellTypeAttr->value("inlineStr");
                }
                else
                {
                    // Set value using the sharedStrings table
                    cellTypeAttr->value("s");
                }
            }
            else if ((m_type == CellType::i64) || (m_type == CellType::f64))
            {
                // Set value for number cell types integer or float
                cellTypeAttr->value("n");

            }
            else
            {
                // Set value for boolean cell type
                cellTypeAttr->value("b");
            }

            // Append attribute to the cell node
            cellNode->append_attribute(cellTypeAttr);

            // Append 'c' node to the xml document
            parentNode->append_node(cellNode);
        }

    }

    void XLSXCell::printValue() const
    {
        switch (m_type)
        {
        case CellType::string:
        {
            std::cout << "XLSXCell (" << std::get<std::string>(m_value) << ")\n";
        } break;

        case CellType::i64:
        {
            std::cout << "XLSXCell (" << std::get<i64>(m_value) << ")\n";
        } break;

        case CellType::f64:
        {
            std::cout << "XLSXCell (" << std::get<f64>(m_value) << ")\n";
        } break;

        case CellType::boolean:
        {
            std::cout << "XLSXCell (" << std::get<bool>(m_value) << ")\n";
        } break;

        default:
        {
            std::cout << " Undefined cell type\n";
        } break;
        }
    }
}