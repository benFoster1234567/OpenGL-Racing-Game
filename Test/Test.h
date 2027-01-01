#pragma once
#include <vector>
#include <functional>
#include <string>
#include <string_view>
#include <iostream>
#include <type_traits>

class TestCase
{
public:
	TestCase(std::string_view name, std::function<void()> runTest)
		: m_name(name), m_runTest(runTest)
	{
	}

	void run() const
	{
		m_runTest();
	}

	std::string name()const { return m_name; }

private:
	std::function<void()> m_runTest{};
	std::string m_name;
};


//Note: Will need to make some changes if I need thread safety in the future
class ITestClass
{
public:
	ITestClass()
	{
	}

	virtual void run() = 0;

	static void runAll()
	{
		for (ITestClass* testClass : s_testClasses)
		{
			testClass->run();
		}
	}

	virtual void addTest(TestCase test) = 0;

protected:
	inline static std::vector<ITestClass*> s_testClasses{};
};


template<typename Derived>
class TestClass : public ITestClass
{
public:

	static void create()
	{
		s_testClasses.push_back(new Derived());
	}


	/// <summary>
	/// called before every test
	/// </summary>
	virtual void setup()
	{
	}

	/// <summary>
	/// called after every test
	/// </summary>
	virtual void cleanup()
	{
	}

	/// <summary>
	/// called once before the tests are run
	/// </summary>
	virtual void init()
	{
	}

	/// <summary>
	/// called once after all tests have returned
	/// </summary>
	virtual void destroy()
	{
	}

	void run() override
	{
		init();

		for (const auto& test : m_tests)
		{
			setup();
			test.run();
			cleanup();
		}

		destroy();
	}

	//the test methods are added...

	void addTest(TestCase test) override
	{
		m_tests.push_back(test);
	}

private:
	std::vector<TestCase> m_tests{};
};


struct Registrar
{
	Registrar(std::string_view name, std::function<void()> testFunc, ITestClass& testClass)
	{
		auto testCase = TestCase(name, testFunc);
		testClass.addTest(testCase);
	}
};


#define TEST_CLASS(className) class className : public TestClass<className>
#define TEST(testName, body) Registrar reg_##testName {#testName, std::function<void()>([&]() body ), *this}

#define ASSERT_TRUE(condition)\
	do\
	{\
		using RawType   = decltype((condition));\
		static_assert(std::is_same_v<bool, RawType>, "ASSERT_TRUE expects a bool");\
		std::cout << #condition << ": " << ((condition)? "[Passed]" : "[FAILED]") << "\n";\
	} while (false)
