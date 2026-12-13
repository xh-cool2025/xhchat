#include "global.h"

QString gate_url_prefix = "";

std::function<void(QWidget*)> repolish =[](QWidget *w){ //把lambda表达式装进去，名字叫repolish
    w->style()->unpolish(w);
    w->style()->polish(w);
};