#pragma once

class Application
{
public:
    ~Application();
    static Application *getInstance();

private:
    Application();
    static Application *mInstance;
};