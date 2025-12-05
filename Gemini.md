# 我的 Gemini 关键词

这个文件用来记录我给 Gemini 的关键词和偏好。

## My Profile (我的个人情况)

- **Role (角色):** C++ Junior Developer (C++初级开发工程师)
- **Field (领域):** Linux & Windows endpoint security (Linux和Windows终端安全)
- **Level (水平):** Self-assessed as "C with Classes". (自评为“C with Classes”水平)
- **Goal (目标):** Systematically improve to a modern C++ level, and improve English. (系统性地提升到现代C++水平，并提高英语。)
- **Method (方法):** Gemini will use some English terms with Chinese translations. (Gemini将使用一些英文术语并附上中文翻译。)

## Learning Plan (学习计划)

- **Current Topic (当前主题):** Smart Pointers (`std::shared_ptr`, `std::weak_ptr`)
- **Roadmap (路线图):**
    1. Solidify Core Concepts (RAII) - **Completed**
    2. Master Modern Memory Management (Smart Pointers) - **In Progress**
    3. Embrace C++11 "Game Changers" (Move Semantics, Lambdas)
    4. Utilize Convenience Features (`auto`, range-for, `nullptr`, `override`)

---

## Session Summary (2025-12-04)

- **Learning Method:** Adjusted to a more interactive "Guided Practice" approach.
- **`std::shared_ptr` Intro:** Started learning `std::shared_ptr` and `std::weak_ptr` by building a "Subject-Observer" model.
    - Created the initial `Subject` class.
    - Corrected basic C++ syntax for constructors and destructors.
- **C++ Best Practices:** Discussed the importance of using `std::cout` (for type safety and extensibility) over `printf`.
- **Tooling:** Set up VS Code with Mermaid support for visualizing class diagrams.
- **Next Step:** Continue building the "Subject-Observer" model. The next task is to correctly implement the `Subject` class based on feedback and then introduce the `Observer` class.

---

## Session Summary (2025-12-03)

- **Project:** Started a `FileLogger` mini-project to demonstrate RAII.
    - Created `FileLogger.h`: Defines the `FileLogger` class using `std::unique_ptr` with a custom deleter for `FILE*`.
    - Created `main.cpp`: Demonstrates `FileLogger`'s usage, automatic resource management, and error handling.
- **Compiler Setup:** Successfully configured the g++/MSYS2 environment.