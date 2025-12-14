================================================================================
               SCHOOL OR ACADEMY MANAGEMENT SYSTEM (AUTH MODULE)
================================================================================

Version:   1.0 (Logic Edition)
Language:  C++
Storage:   Separate Text File for Each User (e.g., user_ali.txt)

[ PROJECT OVERVIEW ]
--------------------------------------------------------------------------------
This is a secure Authentication System designed for Schools or Academies. 
Unlike traditional systems that store all users in one messy file, this system 
creates a dedicated, organized file for every single user.

It focuses on strict data validation, ensuring no duplicate usernames exist 
and providing immediate feedback (Red Color + Beep Sound) on errors.

[ KEY FEATURES ]
--------------------------------------------------------------------------------
1. One-User-One-File Architecture:
   - When a user registers (e.g., Name: Ali), the system automatically 
     creates a specific file named "user_ali.txt".
   - This ensures data is isolated and organized.

2. Auto-Date Stamping:
   - The system automatically detects the computer's current date and saves 
     it inside the user's file upon registration.

3. Smart Retry Logic:
   - If a username is taken, the system does not kick you out. It allows you 
     to try a different username immediately.
   - If a password is wrong during login, it allows you to retry without 
     restarting the program.

4. Error Feedback System:
   - Visual: Error messages appear in RED color.
   - Audio: A warning BEEP sounds when an input is invalid.

[ HOW TO USE ]
--------------------------------------------------------------------------------
1. Register a New User:
   - Select Option 1.
   - Enter a unique Username (System checks if it already exists).
   - Enter a Password.
   - The system will create a file (e.g., user_admin.txt) with your credentials.

2. Login:
   - Select Option 2.
   - Enter your Username.
   - Enter your Password.
   - The system opens your specific file to verify credentials.

[ FILE STRUCTURE ]
--------------------------------------------------------------------------------
* Task_2_School_Auth.cpp : The main source code.
* user_username.txt      : Generated files containing:
                           - Username
                           - Password
                           - Registration Date

[ REQUIREMENTS ]
--------------------------------------------------------------------------------
* Windows OS (Required for Color/Sound functions).
* Any C++ Compiler (Dev-C++, Visual Studio, GCC).

================================================================================
Developed by [Your Name / Apexify Technologies]
================================================================================