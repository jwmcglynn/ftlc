#pragma once
class Hidden;
template <class T> concept Complete = requires { sizeof(T); };
