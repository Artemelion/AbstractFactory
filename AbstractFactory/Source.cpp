#include <iostream>
using namespace std;

class Weapon abstract
{
public:
	virtual void Hit() abstract;
};

class Arbalet : public Weapon
{
public:
	void Hit() override
	{
		cout << "We are shooting from a crossbow\n";
	}
};

class Sword : public Weapon
{
public:
	void Hit() override
	{
		cout << "We are beating with the sword\n";
	}
};





class Movement abstract
{
public:
	virtual void Move() abstract;
};

class FlyMovement : public Movement
{
public:
	void Move() override
	{
		cout << "We are flying\n";
	}
};

class RunMovement : public Movement
{
public:
	void Move()override
	{
		cout << "We are running\n";
	}
};





class Clothes abstract
{
public:
	virtual void Wear() abstract;
};

class Boots : public Clothes
{
public:
	void Wear() override
	{
		cout << "We are wearing boots\n";
	}
};

class Armor : public Clothes
{
public:
	void Wear() override
	{
		cout << "We are wearing armor\n";
	}
};





class HeroFactory abstract
{
public:
	virtual Movement* CreateMovement() abstract;
	virtual Weapon* CreateWeapon() abstract;

	virtual Clothes* CreateBoots() abstract;
	virtual Clothes* CreateArmor() abstract;
};

class ElfFactory : public HeroFactory
{
public:
	Movement* CreateMovement() override
	{
		return new FlyMovement();
	}
	Weapon* CreateWeapon() override
	{
		return new Arbalet();
	}

	Clothes* CreateBoots() override
	{
		return new Boots();
	}
	Clothes* CreateArmor() override
	{
		return new Armor();
	}
};

class WarriorFactory : public HeroFactory
{
public:
	Movement* CreateMovement() override
	{
		return new RunMovement();
	}
	Weapon* CreateWeapon() override
	{
		return new Sword();
	}

	Clothes* CreateBoots() override
	{
		return new Boots();
	}
	Clothes* CreateArmor() override
	{
		return new Armor();
	}
};




class Hero
{
	Weapon* weapon;
	Movement* movement;

	Clothes* boots;
	Clothes* armor;

public:
	Hero(HeroFactory* factory)
	{
		weapon = factory->CreateWeapon();
		movement = factory->CreateMovement();

		boots = factory->CreateBoots();
		armor = factory->CreateArmor();
	}

	~Hero()
	{
		delete weapon;
		delete movement;
		delete boots;
		delete armor;
	}

	void Run()
	{
		movement->Move();
	}

	void Hit()
	{
		weapon->Hit();
	}

	void WearClothes()
	{
		boots->Wear();
		armor->Wear();
	}
};

void main()
{
	HeroFactory* factory = new ElfFactory();
	Hero* hero = new Hero(factory);
	hero->WearClothes();
	hero->Hit();
	hero->Run();
	delete factory;
	delete hero;

	factory = new WarriorFactory();
	hero = new Hero(factory);
	hero->WearClothes();
	hero->Hit();
	hero->Run();
	delete factory;
	delete hero;

	system("pause");
}