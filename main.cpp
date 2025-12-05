#include <iostream>  // For std::cout, std::cerr, std::endl
#include <string>    // For std::string
#include <vector>    // For std::vector (optional, but good for demonstrating scope)
#include <memory>    // For std::shared_ptr and std::weak_ptr
#include "FileLogger.h" // Our custom FileLogger class
#include "shared_ptr/subject.h" // For Subject class
#include "shared_ptr/observer.h" // For Observer and ConcreteObserver class

// This is Step 3: Demonstrate the FileLogger class.
// 这是步骤3：演示 FileLogger 类。

int main() {
    std::cout << "Starting FileLogger demonstration..." << std::endl;
    // 开始 FileLogger 演示...

    // --- Demonstration 1: Basic Logging ---
    // --- 演示1：基本日志记录 ---
    try {
        // Create a FileLogger object. The file "my_log.txt" will be opened.
        // If it doesn't exist, it will be created. If it does, content will be appended.
        // FileLogger 对象在作用域结束时会自动关闭文件（RAII）。
        //
        // 创建一个 FileLogger 对象。文件 "my_log.txt" 将被打开。
        // 如果文件不存在，则会创建它。如果存在，内容将附加在末尾。
        // FileLogger 对象在作用域结束时会自动关闭文件（RAII）。
        FileLogger logger1("my_log.txt");
        std::cout << "Logger 1 created for my_log.txt" << std::endl;

        logger1.log("This is the first message."); // Log a message
        logger1.log("Another line for the log.");  // Log another message

        std::cout << "Messages logged successfully by logger1." << std::endl;

        // When logger1 goes out of scope (at the end of main or try block),
        // its destructor will be called, which in turn calls UniqueFilePtr's destructor,
        // finally closing "my_log.txt" via FileDeleter (fclose). This is RAII!
        //
        // 当 logger1 离开作用域时（在 main 或 try 块结束时），
        // 它的析构函数将被调用，进而调用 UniqueFilePtr 的析构函数，
        // 最终通过 FileDeleter (fclose) 关闭 "my_log.txt"。这就是 RAII！

    } catch (const std::runtime_error& e) {
        std::cerr << "Error creating logger1: " << e.what() << std::endl;
    }

    std::cout << "\n--- Demonstration 2: Logging within a block scope ---" << std::endl;
    // --- 演示2：在块作用域内记录日志 ---
    { // Start a new block scope
        FileLogger block_logger("block_log.txt");
        std::cout << "Block logger created for block_log.txt" << std::endl;
        block_logger.log("This message is from inside the block.");
        block_logger.log("It will close when the block ends.");
        // block_logger goes out of scope here, and "block_log.txt" is closed.
        // block_logger 在此处离开作用域，"block_log.txt" 被关闭。
        std::cout << "Block logger finished and file closed." << std::endl;
    } // End of block scope


    std::cout << "\n--- Demonstration 3: Attempting to copy (will cause compile error) ---" << std::endl;
    // --- 演示3：尝试拷贝（会引起编译错误） ---
    // Uncomment the following lines to see the compile-time error:
    // 取消注释以下行以查看编译时错误：
    // try {
    //     FileLogger original_logger("original.txt");
    //     std::cout << "Original logger created." << std::endl;
    //     original_logger.log("Message from original.");
    //
    //     // FileLogger copied_logger = original_logger; // COMPILE ERROR: call to deleted constructor
    //     // copied_logger.log("Message from copy.");
    //
    //     // FileLogger another_logger("another.txt");
    //     // another_logger = original_logger; // COMPILE ERROR: call to deleted copy assignment operator
    //
    // } catch (const std::runtime_error& e) {
    //     std::cerr << "Error in copy attempt: " << e.what() << std::endl;
    // }
    std::cout << "Copying FileLogger is disallowed (compile-time error)." << std::endl;
    std::cout << "This ensures unique ownership and prevents accidental resource sharing issues." << std::endl;
    std::cout << "If you uncomment the commented-out lines above and try to compile, you will see an error." << std::endl;

    std::cout << "\n--- Demonstration 4: Error Handling ---" << std::endl;
    // --- 演示4：错误处理 ---
    try {
        // Attempt to create a FileLogger with an invalid path (e.g., a directory name if system allows)
        // Note: Actual behavior might vary based on OS and permissions.
        //
        // 尝试使用无效路径创建 FileLogger（例如，如果系统允许，使用目录名）
        // 注意：实际行为可能因操作系统和权限而异。
        FileLogger error_logger("/non_existent_dir/error_log.txt"); // Assuming this path is invalid
        std::cout << "Error logger created (this line should not be reached)." << std::endl;
        error_logger.log("This should not be logged.");
    } catch (const std::runtime_error& e) {
        std::cerr << "Caught expected error: " << e.what() << std::endl;
    }

    std::cout << "\nFileLogger demonstration finished." << std::endl;

    std::cout << "\n\n--- Starting Subject-Observer Pattern Demonstration ---" << std::endl;

    // Create a shared_ptr to a Subject
    std::shared_ptr<Subject> subject = std::make_shared<Subject>();

    // Create shared_ptr to ConcreteObservers
    std::shared_ptr<ConcreteObserver> observer1 = std::make_shared<ConcreteObserver>("Observer A");
    std::shared_ptr<ConcreteObserver> observer2 = std::make_shared<ConcreteObserver>("Observer B");

    // Register observers with the subject
    subject->registerObserver(observer1);
    subject->registerObserver(observer2);

    std::cout << "\nSubject is doing something, notifying observers..." << std::endl;
    subject->doSomething(); // This should notify Observer A and B

    {
        // Create another observer within a local scope to demonstrate weak_ptr handling
        std::shared_ptr<ConcreteObserver> observer3 = std::make_shared<ConcreteObserver>("Observer C (local)");
        subject->registerObserver(observer3);
        std::cout << "\nSubject is doing something again, Observer C should also be notified..." << std::endl;
        subject->doSomething(); // All three observers should be notified
    } // Observer C (local) goes out of scope here, its shared_ptr count drops to 0, and it is destroyed.

    std::cout << "\nObserver C (local) has gone out of scope and should be destroyed." << std::endl;
    std::cout << "Subject is doing something one last time, Observer A and B should still be notified..." << std::endl;
    subject->doSomething(); // Only Observer A and B should be notified now, as Observer C's weak_ptr in Subject should be expired.

    // Unregister observer1
    std::cout << "\nUnregistering Observer A..." << std::endl;
    subject->unregisterObserver(observer1);
    subject->doSomething(); // Only Observer B should be notified now.

    std::cout << "\nSubject-Observer Pattern Demonstration Finished." << std::endl;

    return 0;
}
