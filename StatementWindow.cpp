#include <iostream>

class Character {
private:
	int status[4] = { 0, }; // index[0]: HP, index[1]: MP, index[2]: Atk, index[3]: Def
	int level = 1;
public:
	Character();
	int getHP() { return status[0]; }
	int getMP() { return status[1]; }
	int getAtk() { return status[2]; }
	int getDef() { return status[3]; }
	void hpUp() { status[0] += 20; }
	void mpUp() { status[1] += 20; }
	void setAtkTwice() { status[2] *= 2; }
	void setDefTwice() { status[3] *= 2; }
	void levelUp() { level += 1; }
	void printStat() { std::cout << "레벨: " << level << " HP: " << status[0] << " MP : " << status[1] << " 공격력 : " << status[2] << " 방어력 : " << status[3] << std::endl; }
};
Character::Character() {
	while (1) {
		std::cout << "HP와 MP를 입력해주세요: ";
		std::cin >> status[0] >> status[1];
		if ((status[0] <= 50) || (status[1] <= 50)) {
			std::cout << "HP, MP는 값이 50보다 커야합니다." << std::endl;
			continue;
		}
		break;
	}
	while (1) {
		std::cout << "공격력과 방어력을 입력해주세요: ";
		std::cin >> status[2] >> status[3];
		if ((status[2] <= 0) || (status[3] <= 0)) {
			std::cout << "공격력, 방어력은 0보다 커야합니다." << std::endl;
			continue;
		}
		break;
	}
}

class Potion {
private:
	int HPPotion = 0;
	int MPPotion = 0;
public:
	void setPotion(int count, int* p_HPPotion, int* p_MPPotion) { HPPotion = count; MPPotion = count; }
	void printTotalAmountPotion() { std::cout << "남은 HP/MP 포션 개수: " << HPPotion << "/" << MPPotion << std::endl; }
	int getHPPotion() { return HPPotion; }
	int getMPPotion() { return MPPotion; }
	void useHPPotion() { HPPotion -= 1; }
	void useMPPotion() { MPPotion -= 1; }
	void chargePotion() { HPPotion += 1; MPPotion += 1; }
};

class Game {
public:
	void printMenu();
	void run();
};
void Game::printMenu() {
	std::cout << "==============================================" << std::endl;
	std::cout << "<스탯 관리 시스템>" << std::endl;
	std::cout << "1. HP UP" << std::endl << "2. MP UP" << std::endl << "3. 공격력 UP" << std::endl << "4. 방어력 UP" << std::endl;
	std::cout << "5. 현재 능력치" << std::endl << "6. Level UP" <<std::endl << "0. 나가기" << std::endl;
} 
void Game::run() {
	int hpPotion, mpPotion;
	int select;
	Character player;
	Potion p;
	p.setPotion(5, &hpPotion, &mpPotion);
	std::cout << "* 포션이 지급되었습니다. (HP, MP 포션 각 5개)" << std::endl;
	printMenu();

	while (1) {
		std::cout << "번호를 선택해주세요: ";
		std::cin >> select;
		if (select == 0) {
			std::cout << "프로그램을 종료합니다." << std::endl;
			break;
		}
		if (select == 1) {
			std::cout << "* HP가 20 증가되었습니다. 포션이 1개 차감됩니다." << std::endl;
			player.hpUp();
			p.useHPPotion();
			std::cout << "현재 HP: " << player.getHP() << std::endl;
			std::cout << "남은 HP 포션 수: " << p.getHPPotion() << std::endl;
		}
		else if (select == 2) {
			std::cout << "* MP가 20 증가되었습니다. 포션이 1개 차감됩니다." << std::endl;
			player.mpUp();
			p.useMPPotion();
			std::cout << "현재 MP: " << player.getMP() << std::endl;
			std::cout << "남은 MP 포션 수: " << p.getMPPotion() << std::endl;
		}
		else if (select == 3) {
			std::cout << "* 공격력이 2배로 증가되었습니다." << std::endl;
			player.setAtkTwice();
			std::cout << "현재 공격력: " << player.getAtk() << std::endl;
		}
		else if (select == 4) {
			std::cout << "* 방어력이 2배로 증가되었습니다." << std::endl;
			player.setDefTwice();
			std::cout << "현재 방어력: " << player.getDef() << std::endl;
		}
		else if (select == 5)
			player.printStat();
		else if (select == 6) {
			std::cout << "* 레벨업! HP/MP 포션이 지급됩니다." << std::endl;
			player.levelUp();
			p.chargePotion();
			p.printTotalAmountPotion();
		}
	}
}

int main() {
	Game g;
	g.run();
}