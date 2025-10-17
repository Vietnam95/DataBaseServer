#pragma once
#include "stdafx.h"
#include "../Common/Common.h"
enum MessageId
{
    MsgNone = 0
    , CallDBReq
};
// Class wrap message
class MsgWrapBase
{
protected:
    MessageId    m_enmMessageId;          // Message id
    std::vector<char> m_binaryMsg;        // binary msg
public:
    // Contructor
    MsgWrapBase()
    {
        clear();
    }

    // Contructor with param
    MsgWrapBase(const MessageId enmMsgId, const std::vector<char>& charMsg)
        :m_enmMessageId(enmMsgId)
        , m_binaryMsg(charMsg)
    {
    }

    // Get msg id
    const MessageId getMessageId() const
    {
        return m_enmMessageId;
    }

    // Get msg
    const std::vector<char> getMessage() const
    {
        return m_binaryMsg;
    }

    friend class boost::serialization::access;
    // Convert msg to binary
    const std::vector<char> toBinary() const
    {
        std::ostringstream stream;
        boost::archive::binary_oarchive archive(stream, boost::archive::no_header);
        archive << *this;

        std::string adapter = stream.str();
        return std::vector<char>(adapter.begin(), adapter.end());
    }

    // show details as string
    const std::string toString() const
    {
        return boost::io::str(boost::format("MsgWrapBase, MessageId: %1%, Msg size:[%2%]") % static_cast<uint32_t>(m_enmMessageId) % m_binaryMsg.size());
    }

protected:
    // Boost serialize
    template <typename Archive>
    void serialize(Archive& ar, const unsigned int)
    {
        ar& m_enmMessageId;
        ar& m_binaryMsg;
    }

    // Clear class to default
    void clear()
    {
        m_enmMessageId = MessageId::MsgNone;
        m_binaryMsg = std::vector<char>();
    }

    // operator = override
    MsgWrapBase operator = (const MsgWrapBase& another)
    {
        this->m_enmMessageId = another.m_enmMessageId;
        this->m_binaryMsg = another.m_binaryMsg;
    }
};
BOOST_CLASS_VERSION(MsgWrapBase, 1)