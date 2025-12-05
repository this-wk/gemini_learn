#pragma once
#include "subject.h" // Include Subject to get the Observer base class and Subject itself
#include <iostream>
#include <memory> // For std::shared_ptr

class ConcreteObserver : public Observer
{
public:
    ConcreteObserver(const std::string& name) : name_(name) {
        std::cout << "ConcreteObserver " << name_ << " created at " << this << std::endl;
    }

    ~ConcreteObserver() {
        std::cout << "ConcreteObserver " << name_ << " destroyed at " << this << std::endl;
    }

    void update(Subject& subject) override {
        std::cout << "Observer " << name_ << " received update from Subject at " << &subject << std::endl;
        // In a real application, the observer would react to the subject's state change here.
    }

private:
    std::string name_;
};
