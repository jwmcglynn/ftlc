#pragma once
struct Test { virtual ~Test() {} virtual int get() = 0; };
struct Factory { virtual ~Factory() {} virtual Test* make() = 0; };
struct MetaFactory { virtual ~MetaFactory() {} virtual Factory* make() = 0; };
template <class T> struct FactoryOf : Factory { Test* make() override { return new T(); } };
template <class T> struct MetaFactoryOf : MetaFactory { Factory* make() override { return new FactoryOf<T>(); } };
struct Registry { MetaFactory* first = nullptr; MetaFactory* second = nullptr; };
Registry& registry();
