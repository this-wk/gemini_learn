#pragma once
#include <iostream>
#include <vector>
#include <memory> // For std::shared_ptr and std::weak_ptr

// Forward declaration to avoid circular dependencies
class Subject; 

class Observer
{
public:
    // Pure virtual function to be implemented by concrete observers
    virtual void update(Subject& subject) = 0; 
    virtual ~Observer() = default; // Virtual destructor for proper cleanup
};

class Subject
{
public:
    Subject() {
        std::cout << "Subject created at " << this << std::endl;
    }

    void doSomething()
    {
        std::cout << "Subject " << this << " is doing something." << std::endl;
        notifyObservers(); // Notify observers when something happens
    }

    ~Subject()
    {
        std::cout << "Subject destroyed at " << this << std::endl;
    }

    void registerObserver(std::shared_ptr<Observer> observer) {
        // Store observers as weak_ptr to prevent circular references
        observers_.push_back(observer);
    }

    void unregisterObserver(std::shared_ptr<Observer> observer) {
        // In a real scenario, you'd need a more robust way to identify and remove the observer
        // For simplicity, we'll iterate and compare raw pointers for now
        // This will be improved with proper observer management.
        for (auto it = observers_.begin(); it != observers_.end(); ++it) {
            if (it->lock() == observer) {
                observers_.erase(it);
                break;
            }
        }
    }

private:
    void notifyObservers() {
        for (std::weak_ptr<Observer> w_observer : observers_) {
            if (std::shared_ptr<Observer> s_observer = w_observer.lock()) {
                s_observer->update(*this);
            }
        }
    }

    std::vector<std::weak_ptr<Observer>> observers_; // Use weak_ptr to prevent circular dependencies
};
