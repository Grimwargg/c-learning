#include "STACC.hpp"
#include "STACC_Card.hpp"


td::STACC::STACC()
    : m_pSTACC_Card{ new STACC_Card() }
{}

td::STACC::~STACC()
{
    delete m_pSTACC_Card;
}