#pragma once
#include "Value.h"
#include <unordered_map>
#include <string>

class Environment {
public:
	Environment* enclosing = nullptr;

	std::unordered_map<std::string, Value> values;
	
	void define(const std::string& name, Value value) {
		values[name] = value;
	}

	void assign(const std::string& name, Value value) {
		if (values.contains(name)) {
			values[name] = value;
			return;
		}

		if (enclosing) {
			enclosing->assign(name, value);
			return;
		}

		//throw std::runtime_error("Undefined variable: " + name);
		printf("Undefined variable: %s\n", name.c_str());
	}

	Value get(const std::string& name) {
		if (values.contains(name))
			return values[name];

		if (enclosing)
			return enclosing->get(name);

		//throw std::runtime_error("Undefined variable: " + name);
		printf("Undefined variable %s\n", name.c_str());
		return Value();
	}
};