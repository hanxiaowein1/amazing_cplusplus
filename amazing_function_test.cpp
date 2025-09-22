#include "amazing_function.h"
#include "unit_test.h"

namespace{
class CallableHolder
{
public:
    std::shared_ptr<Callable> callable;
    std::any execute()
    {
        return this->callable->execute();
    }
    void set_function(std::shared_ptr<Callable> in_callable)
    {
        this->callable = in_callable;
    }
};
}


// Example functions
static int add(int a, int b) { return a + b; }
static double multiply(double a, double b) { return a * b; }
static void printMessage() { std::cout << "Function executed!" << std::endl; }
static std::string greet(const std::string& name) { return "Hello, " + name + "!"; }

TEST(GlobalTest, execute_stored_function_solution_1)
{
    std::vector<std::shared_ptr<Callable>> functionList;
    
    // Add functions with different signatures
    functionList.push_back(make_callable(add, 10, 20));
    functionList.push_back(make_callable(multiply, 3.14, 2.0));
    functionList.push_back(make_callable(printMessage));
    
    // Execute all functions
    for (const auto& func : functionList) {
        try {
            auto result = func->execute();
            
            if (result.type() == typeid(int)) {
                std::cout << "Result: " << std::any_cast<int>(result) << std::endl;
            } else if (result.type() == typeid(double)) {
                std::cout << "Result: " << std::any_cast<double>(result) << std::endl;
            } else {
                std::cout << "Void function executed" << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    
    return;
}

TEST(GlobalTest, execute_stored_function_solution_2)
{
    std::vector<FunctionWrapper> functionList;

    // Add functions with different signatures
    functionList.emplace_back(add, 5, 3);
    functionList.emplace_back(multiply, 2.5, 4.0);
    functionList.emplace_back(greet, "World");

    // Execute and handle different return types
    for (auto& wrapper : functionList) {
        auto result = wrapper.execute();

        if (result.type() == typeid(int)) {
            std::cout << "Integer result: " << std::any_cast<int>(result) << std::endl;
        }
        else if (result.type() == typeid(double)) {
            std::cout << "Double result: " << std::any_cast<double>(result) << std::endl;
        }
        else if (result.type() == typeid(std::string)) {
            std::cout << "String result: " << std::any_cast<std::string>(result) << std::endl;
        }
        else if (result.type() == typeid(nullptr)) {
            std::cout << "Void function executed" << std::endl;
        }
    }

    return;
}

TEST(GlobalTest, callable_holder_test)
{
    CallableHolder callable_holder;
    std::shared_ptr<Callable> callable = make_callable(add, 10, 20);
    callable_holder.set_function(callable);
    auto result = callable_holder.execute();
    if (result.type() == typeid(int))
    {
        std::cout << "Integer result: " << std::any_cast<int>(result) << std::endl;
    }
    else
    {
        std::cout << "cannot handle non Integer result" << std::endl;
    }
}
