#ifndef __CLEAR_SCREEN_FUNCTION_H_
#define __CLEAR_SCREEN_FUNCTION_H_

#include <iostream>
#include <new>

#include "../Core/Core.h"
#include "../DataTypes/DataTypes.h"
#include "../Exceptions/Exceptions.h"

namespace Functions
{
    using namespace Core;
    using namespace DataTypes;
    using namespace Exceptions;

    class ClearScreen : public Function
    {
    public:
        ClearScreen() = default;
        ClearScreen(ClearScreen const& otherFunction) = default;
        ClearScreen(ClearScreen&& otherFunction) noexcept = default;
        ~ClearScreen() noexcept = default;

        ClearScreen& operator=(ClearScreen const& otherFunction) = default;
        ClearScreen& operator=(ClearScreen&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* ClearScreen::getClone() const
    {
        return new ClearScreen(*this);
    }

    std::string ClearScreen::trigger() const
    {
        return "clear";
    }

    void ClearScreen::checkExpressionsCount(size_t count) const
    {
        if (count != 0)
        {
            throw FunctionException("ClearScreenFunction must have zero arguments!!!");
        }
    }
    
    std::string ClearScreen::getResultType() const
    {
        return "Data - Void";
    }
    
    Data* ClearScreen::getResult(std::vector<Data*> const& arguments) const
    {
        std::cout << "\033[2J\033[1;1H";
        std::cout << "ThisFunc Interpretator:" << std::endl;
        std::cout << std::endl;
        std::cout << "clear()" << std::endl;
        return new Void();
    }

    void ClearScreen::checkExpression(size_t index, Expression const* expression) const
    {
        return;
    }
}

#endif