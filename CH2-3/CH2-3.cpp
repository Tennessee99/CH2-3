#include <string>
#include <iostream>

using namespace std;

// Item class 정의
class Item
{
public:
	Item()  // 기본 생성자 추가
		: name_(""), price_(0)
	{
	}

	Item(const std::string& name, int price)  // 각 멤버 변수를 세팅
		: name_(name), price_(price)
	{
	}

	const std::string& GetName() const
	{
		return name_;
	}

	int GetPrice() const
	{
		return price_;
	}

	void PrintInfo() const
	{
		cout << "[이름: " << name_ << ", 가격: " << price_ << "G]" << endl;
	}

	void Clear()
	{
		name_ = "";
		price_ = 0;
	}

private:
	std::string name_;
	int price_;
};

// Inventory<T> class 정의
template<typename T>
class Inventory
{
public:
	Inventory(int capacity = 10);  // 동적 배열 생성
	~Inventory();                  // 동적 배열 해제

	// size_++을 활용하여 아이템을 배열에 배치
	// - 예외처리 : capacity_를 초과한다면?
	void AddItem(const T& item);
	void RemoveLastItem();         // size_--을 활용하여 마지막 아이템을 Clear
	int GetSize() const;           // size_
	int GetCapacity() const;       // capacity_
	void PrintAllItems() const;    // size_만큼 for를 돌면서 item의 정보를 출력

private:
	T* pItems_;
	int capacity_;
	int size_;
};

template<typename T>
Inventory<T>::Inventory(int capacity)
	: capacity_(capacity), size_(0)
{
	if (capacity_ <= 0)
	{
		capacity_ = 1;
	}

	pItems_ = new T[capacity_];
}

template<typename T>
Inventory<T>::~Inventory()
{
	delete[] pItems_;
	pItems_ = nullptr;
}

template<typename T>
void Inventory<T>::AddItem(const T& item)
{
	if (size_ >= capacity_)
	{
		cout << "인벤토리가 꽉 찼습니다!" << endl;
		return;
	}

	pItems_[size_] = item;
	++size_;
}

template<typename T>
void Inventory<T>::RemoveLastItem()
{
	if (size_ <= 0)
	{
		cout << "인벤토리가 비어있습니다." << endl;
		return;
	}

	pItems_[size_ - 1].Clear();
	--size_;
}

template<typename T>
int Inventory<T>::GetSize() const
{
	return size_;
}

template<typename T>
int Inventory<T>::GetCapacity() const
{
	return capacity_;
}

template<typename T>
void Inventory<T>::PrintAllItems() const
{
	if (size_ == 0)
	{
		cout << "비어있음" << endl;
		return;
	}

	for (int i = 0; i < size_; ++i)
	{
		pItems_[i].PrintInfo();
	}
}

int main()
{
	Inventory<Item>* itemInventory = new Inventory<Item>();

	for (int i = 0; i < 11; ++i)
	{
		itemInventory->AddItem(Item("Item" + std::to_string(i), i * 100));
	}

	itemInventory->PrintAllItems();

	delete itemInventory;

	return 0;
}