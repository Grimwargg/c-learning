#pragma once

class tdApp
{
    public:
        
        tdApp();

        virtual void onCreate() {}
        void run();
        virtual void onQuit() {}

    private:

        bool m_isRunning {true};
};

