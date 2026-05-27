#pragma once

class CGetCharCls
{
public:
    CGetCharCls();
    ~CGetCharCls();

public:
    int  get_char(void); 

private:
    bool m_binit;
    void init_keyboard(void);
    void free_keyboard(void);
};
