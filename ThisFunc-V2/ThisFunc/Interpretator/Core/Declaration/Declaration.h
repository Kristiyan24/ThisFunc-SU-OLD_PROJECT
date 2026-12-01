#ifndef __DECLARATION_H_
#define __DECLARATION_H_

#include <iostream>
#include <new>

#include "../Function/Function.h"

//Forward Declaration
namespace Solvers
{
	class SyntaxNode;
	class SyntaxTree;
}

namespace Core
{
	using SyntaxNode = Solvers::SyntaxNode;
	using SyntaxTree = Solvers::SyntaxTree;

	class Declaration : public Function
	{
	public:
		Declaration(SyntaxTree* tree, std::string const& name);
		Declaration(Declaration const& otherDeclaration) = default;
		Declaration(Declaration&& otherDeclaration) noexcept = default;
		~Declaration() noexcept;

		Declaration& operator=(Declaration const& otherDeclaration) = default;
		Declaration& operator=(Declaration&& otherDeclaration) noexcept = default;

		virtual void setTree(SyntaxTree* tree);
		virtual SyntaxTree* getTree() const;
		
		virtual std::string getName() const override;
		virtual std::string getTrigger() const override;

		virtual Declaration* getClone() const override;
		virtual Result* getResult(std::vector<Argument*> const& arguments) const override;

	protected:
		virtual void setVariables(SyntaxTree& tree, std::vector<Argument*> const& arguments) const;

	private:
		SyntaxTree* tree;
		std::string name;
	};
}

#endif