 ```mermaid
 classDiagram
     direction LR

     class FileDeleter {
         +operator()(FILE* ptr) void
     }

     class UniqueFilePtr {
         <<alias>>
         std::unique_ptr~FILE, FileDeleter~
     }

     class FileLogger {
         -UniqueFilePtr file_ptr_
         -string filename_
         +FileLogger(const string& filename)
         +log(const string& message) void
         +FileLogger(const FileLogger&) = delete
         +operator=(const FileLogger&) = delete
    }

     class MainApp {
         <<application>>
         +main() int
     }

     FileLogger "1" *-- "1" UniqueFilePtr : owns
     UniqueFilePtr ..> FileDeleter : uses as deleter
     MainApp ..> FileLogger : instantiates and uses
     ```