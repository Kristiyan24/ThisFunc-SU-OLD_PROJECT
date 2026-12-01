#include "Interpretator/Interpretator.h"

int main(int argc, char** argv)
{   
    Interpretator& iterpretator = Interpretator::getInstance();
    iterpretator.run(argc, argv);

    return 0;
}
