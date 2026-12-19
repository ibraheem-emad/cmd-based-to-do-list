#pragma once
#include <string>
#include "date.h"
#include "nlohmann/json.hpp"

class tasks
{

private:
	std::string name{"no name"};
	std::string description{"no description"};
	date implementation_date{};
	bool completion_state{false};

public:
	tasks() = default;

	tasks(std::string name_, std::string description_, date implementation_date_) : name(name_),
																					description(description_),
																					implementation_date(implementation_date_)
	{
	}

	void display_description() const;
	void display_implementation_date() const;
	bool is_complete() const;
	std::string get_name() const;
	void change_completion_state();

	friend void to_json(nlohmann::json &j, const tasks &t);
	friend void from_json(const nlohmann::json &j, tasks &t);
};