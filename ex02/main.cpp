#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

#define ZOO_SIZE 6

static void	title(const std::string &text)
{
	std::cout << std::endl << "===== " << text << " =====" << std::endl;
}

int	main()
{
	// const Animal	*nope = new Animal();	// does NOT compile: Animal is abstract
	// Animal			stackNope;				// does NOT compile either

	title("Subject test");
	{
		const Animal	*j = new Dog();
		const Animal	*i = new Cat();

		delete j; //should not create a leak
		delete i;
	}

	title("Array of Animals: half Dogs, half Cats");
	{
		const Animal	*zoo[ZOO_SIZE];

		for (int k = 0; k < ZOO_SIZE; k++)
		{
			if (k < ZOO_SIZE / 2)
				zoo[k] = new Dog();
			else
				zoo[k] = new Cat();
		}
		std::cout << "--- sounds ---" << std::endl;
		for (int k = 0; k < ZOO_SIZE; k++)
		{
			std::cout << zoo[k]->getType() << ": ";
			zoo[k]->makeSound();
		}
		std::cout << "--- deleting every Animal ---" << std::endl;
		for (int k = 0; k < ZOO_SIZE; k++)
			delete zoo[k];
	}

	title("Deep copy: Dog copy constructor");
	{
		Dog	original;

		original.getBrain()->setIdea(0, "Chase the cat");
		Dog	copy(original);

		copy.getBrain()->setIdea(0, "Sleep all day");
		std::cout << "original idea 0: " << original.getBrain()->getIdea(0) << std::endl;
		std::cout << "copy idea 0:     " << copy.getBrain()->getIdea(0) << std::endl;
		std::cout << "original brain address: " << original.getBrain() << std::endl;
		std::cout << "copy brain address:     " << copy.getBrain() << std::endl;
	}

	title("Deep copy: Cat copy assignment operator");
	{
		Cat	a;
		Cat	b;

		a.getBrain()->setIdea(0, "Knock the glass off the table");
		b = a;
		b.getBrain()->setIdea(0, "Ignore the humans");
		std::cout << "a idea 0: " << a.getBrain()->getIdea(0) << std::endl;
		std::cout << "b idea 0: " << b.getBrain()->getIdea(0) << std::endl;
		std::cout << "a brain address: " << a.getBrain() << std::endl;
		std::cout << "b brain address: " << b.getBrain() << std::endl;
	}

	title("Deep copy: copy dies first, original must survive");
	{
		Dog	basic;

		basic.getBrain()->setIdea(1, "Bury a bone");
		{
			Dog	tmp = basic;
		}
		std::cout << "basic still remembers: " << basic.getBrain()->getIdea(1) << std::endl;
	}

	title("Self-assignment");
	{
		Dog	d;

		d.getBrain()->setIdea(0, "I am still me");
		Dog	&same = d;

		d = same; // written this way because clang rejects "d = d" with -Werror
		std::cout << "d idea 0: " << d.getBrain()->getIdea(0) << std::endl;
	}

	title("Animal pointers and references still work");
	{
		Cat		cat;
		Animal	&ref = cat;
		Animal	*ptr = &cat;

		ref.makeSound();
		ptr->makeSound();
		std::cout << "type through reference: " << ref.getType() << std::endl;
	}

	title("Wrong classes still work as in ex00");
	{
		const WrongAnimal	*w = new WrongCat();

		w->makeSound();
		delete w;
	}
	return (0);
}
