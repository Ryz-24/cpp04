#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

static void	title(const std::string &text)
{
	std::cout << std::endl << "===== " << text << " =====" << std::endl;
}

int	main()
{
	title("Subject test");
	{
		const Animal	*meta = new Animal();
		const Animal	*j = new Dog();
		const Animal	*i = new Cat();

		std::cout << j->getType() << " " << std::endl;
		std::cout << i->getType() << " " << std::endl;
		i->makeSound(); //will output the cat sound!
		j->makeSound();
		meta->makeSound();

		delete meta;
		delete j;
		delete i;
	}

	title("Wrong classes (no virtual makeSound)");
	{
		const WrongAnimal	*meta = new WrongAnimal();
		const WrongAnimal	*i = new WrongCat();

		std::cout << meta->getType() << " " << std::endl;
		std::cout << i->getType() << " " << std::endl;
		i->makeSound(); //will output the WrongAnimal sound!
		meta->makeSound();

		delete meta;
		delete i;
	}

	title("WrongCat used directly (not through a base pointer)");
	{
		WrongCat	wc;

		wc.makeSound(); //here the WrongCat sound is printed
	}

	title("Objects on the stack");
	{
		Dog	dog;
		Cat	cat;

		std::cout << dog.getType() << ": ";
		dog.makeSound();
		std::cout << cat.getType() << ": ";
		cat.makeSound();
	}

	title("Base references to derived objects");
	{
		Dog		dog;
		Animal	&ref = dog;

		std::cout << "Reference type: " << ref.getType() << std::endl;
		ref.makeSound();
	}

	title("Copy constructor and copy assignment");
	{
		Dog	original;
		Dog	copy(original);
		Cat	cat1;
		Cat	cat2;

		cat2 = cat1;
		std::cout << "copy type: " << copy.getType() << std::endl;
		std::cout << "cat2 type: " << cat2.getType() << std::endl;
		copy.makeSound();
		cat2.makeSound();
	}

	title("Array of Animal pointers");
	{
		const Animal	*zoo[4];

		zoo[0] = new Dog();
		zoo[1] = new Cat();
		zoo[2] = new Dog();
		zoo[3] = new Cat();
		for (int k = 0; k < 4; k++)
		{
			std::cout << zoo[k]->getType() << " says: ";
			zoo[k]->makeSound();
		}
		for (int k = 0; k < 4; k++)
			delete zoo[k];
	}
	return (0);
}
