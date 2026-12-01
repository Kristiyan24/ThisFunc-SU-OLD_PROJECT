#ifndef __TEXT_H_
#define __TEXT_H_

#include <iostream>
#include <new>

#include "../Core/Core.h"

namespace DataTypes
{
    using Data = Core::Data;
    using DataException = Exceptions::DataException;

    class Text : public Data
    {
    public:
        Text();
        Text(std::string const& text);
        Text(Text const& otherText);
        Text(Text&& otherText) noexcept;
        ~Text() noexcept = default;

        Text& operator=(Text const& otherText);
        Text& operator=(Text&& otherText) noexcept;

        friend std::ostream& operator<<(std::ostream& os, Text const& otherText);
        friend std::istream& operator>>(std::istream& is, Text& otherText);

        virtual Data* getResult(std::vector<Data*> const& arguments = {}) const;
        
        virtual Expression* getClone() const override;
        virtual std::string dataType() const override;

    protected:
        virtual void output(std::ostream& out) const override;

    protected:
        void Copy(Text const& otherText);
        void Move(Text&& otherText) noexcept;
        void Free() noexcept;

    private:
        std::string text;

    };

    Text::Text()
    {

    }

    Text::Text(std::string const& text) : text(text)
    {

    }

    Text::Text(Text const& otherText)
    {
        this->Copy(otherText);
    }

    Text::Text(Text&& otherText) noexcept
    {
        this->Move(std::move(otherText));
    }

    Text& Text::operator=(Text const& otherText)
    {
        if (this != &otherText)
        {
            this->Copy(otherText);
        }
        return *this;
    }

    Text& Text::operator=(Text&& otherText) noexcept
    {
        if (this != &otherText)
        {
            this->Move(std::move(otherText));
        }
        return *this;
    }

    Data* Text::getResult(std::vector<Data*> const& arguments) const
    {
        return (Data*)this;
    }

    Core::Expression* Text::getClone() const
    {
        return new Text(*this);
    }

    std::string Text::dataType() const
    {
        return "Text";
    }

    void Text::output(std::ostream& out) const
    {
        out << this->text;
    }

    void Text::Copy(Text const& otherText)
    {
        this->text = otherText.text;
    }

    void Text::Move(Text&& otherText) noexcept
    {
        this->text = std::move(otherText.text);
    }

    void Text::Free() noexcept
    {
        this->text.clear();
    }

    std::ostream& operator<<(std::ostream& os, Text const& otherText)
    {
        os << otherText.text;
        return os;
    }

    std::istream& operator>>(std::istream& is, Text& otherText)
    {
        is >> otherText.text;
        return is;
    }

}

#endif