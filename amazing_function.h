#ifndef __CHARLES_AMAZING_FUNCTION_H__
#define __CHARLES_AMAZING_FUNCTION_H__


//---------------------------------------store and execute function-----------------------------------------------


#include <iostream>
#include <vector>
#include <memory>
#include <functional>
#include <any>
#include <typeinfo>
//**************solution 1********************
// Base interface
class Callable {
public:
    virtual ~Callable() = default;
    virtual std::any execute() = 0;
};

// Template for different function types
template<typename Func, typename... Args>
class FunctionCall : public Callable {
public:
    FunctionCall(Func func, Args... args) 
        : func_(func), args_(std::make_tuple(args...)) {}
    
    std::any execute() override {
        if constexpr (std::is_same_v<decltype(std::apply(func_, args_)), void>) {
            std::apply(func_, args_);
            return nullptr; // Return empty any for void functions
        }
        else {
            return std::apply(func_, args_);
        }
    }
    
private:
    Func func_;
    std::tuple<Args...> args_;
};

// Helper function to create shared_ptr
template<typename Func, typename... Args>
std::shared_ptr<Callable> make_callable(Func func, Args... args) {
    return std::make_shared<FunctionCall<Func, Args...>>(func, args...);
}


//**************solution 2**************************
class FunctionWrapper {
public:
    template<typename Func, typename... Args>
    FunctionWrapper(Func func, Args... args) {
        // Store function and arguments
        storedFunction = [func, args...]() -> std::any {
            if constexpr (std::is_same_v<decltype(func(args...)), void>) {
                func(args...);
                return nullptr;
            }
            else {
                return func(args...);
            }
        };
    }

    std::any execute() {
        return storedFunction();
    }

private:
    std::function<std::any()> storedFunction;
};

#endif