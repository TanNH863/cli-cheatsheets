#pragma once

#ifndef OPTION_H
#define OPTION_H

#include <string>
#include <vector>

class Option {
private:
    std::string name;
    std::string description;
    bool selected;
    std::string command;

public:
    Option() : name(""), description(""), selected(false), command("") {}

    Option(std::string name, std::string description, bool selected, std::string command) 
        : name(name), description(description), selected(selected), command(command) {}

    // Getters
    std::string getName() const {
        return name;
    }

    std::string getDescription() const {
        return description;
    }

    bool isSelected() const {
        return selected;
    }

    std::string getCommand() const {
        return command;
    }

    // Setters
    void setName(const std::string& name) {
        this->name = name;
    }

    void setDescription(const std::string& description) {
        this->description = description;
    }

    void setSelected(bool selected) {
        this->selected = selected;
    }

    void setCommand(const std::string& command) {
        this->command = command;
    }
};


std::vector<Option> options = {
	{
		"Git Configuration",
		"Set default branch to main and global configs",
		false,
		"git config --global init.defaultBranch main"
	},
	{
		"Common CLI Utils",
		"Install curl, htop, jq, tree via package manager",
		false,
		"sudo apt-get install -y curl htop jq tree || brew install curl htop jq tree"
	},
	{
		"Docker Check",
		"Verify Docker and Docker Compose installation",
		false,
		"docker --version && docker compose version"
	},
	{
		"Zsh & Setup",
		"Setup shell configurations",
		false,
		"echo 'Configuring Zsh... (placeholder)'"
	},
	{
		"Python Installation",
		"Install Python on Ubuntu",
		true,
		"sudo apt-get update && sudo apt install python3 python3-pip python3-venv -y"
	},
};


#endif // OPTION_H
