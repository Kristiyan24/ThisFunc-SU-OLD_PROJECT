#include "Declaration.h"
#include "../Variable/Variable.h"
#include "../../Solvers/Solvers.h"

#ifdef _DEBUG
#include "../../Debuger/Debuger.h"
#endif

namespace Core
{
	using namespace Solvers;

	Declaration::Declaration(SyntaxTree* tree, std::string const& name) : tree(tree), name(name)
	{

	}

	Declaration::~Declaration() noexcept
	{
		name.clear();
		cleanTree(tree);
		delete tree;
	}

	std::string Declaration::getName() const
	{
		return std::string("Declaration") + "[" + getTrigger() + "]";
	}

	std::string Declaration::getTrigger() const
	{
		return name;
	}

	void Declaration::setTree(SyntaxTree* otherTree)
	{
		delete tree;
		tree = otherTree;
	}

	SyntaxTree* Declaration::getTree() const
	{
		return tree;
	}

	Declaration* Declaration::getClone() const
	{
		return new Declaration(*this);
	}

	Result* Declaration::getResult(std::vector<Argument*> const& arguments) const
	{
		if (!tree) {
			throw CoreException("Declaration must be initialized to get the result!!!");
		}

		SyntaxTree* solveTree = copyTree(tree);

		try {
			setVariables(*solveTree, arguments);
		}
		catch (InterpretatorException const& exception) {
			throw exception;
		}

		ExpressionSolver solver(solveTree);
		Expression* result = solver.getResult();

		delete solveTree;
		return result;
	}

	void Declaration::setVariables(SyntaxTree& tree, std::vector<Argument*> const& arguments) const
	{
		std::vector<Variable*> variables;
		tree.getVariables(variables);
		std::sort(variables.begin(), variables.end(), [](Variable* var1, Variable* var2) {
			return (*var1) < (*var2);
		});

		if (variables.size() > 0)
		{
			Variable* max = dynamic_cast<Variable*>(variables.back());
			if (arguments.size() - 1 > (size_t)(*max)) {
				throw FunctionException("This function does not require that much arguments!!!");
			}
		}

		for (Variable* variable : variables)
		{
			size_t index = (size_t)*variable;
			variable->setExpression(arguments[index]);
		}
	}	
}