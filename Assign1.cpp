#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

class character
{
private:
	int* status;
	int hppotioncnt;
	int mppotioncnt;
	int mylevel;
	int statrand;
	int valrand;
	
	void setPotion(int count, int* p_HPPotion, int* p_MPPotion)
	{
		*p_HPPotion = count;
		*p_MPPotion = count;
	}
	void addPotion(int count, int* p_HPPotion, int* p_MPPotion)
	{
		*p_HPPotion += count;
		*p_MPPotion += count;
	}
	
public:
	void using_hppotion()
	{
		if (hppotioncnt > 0)
		{
			hppotioncnt--;
			status[0] += 20;
			cout << "* HP가 20 증가되었습니다. 포션이 1개 차감됩니다." << endl;
			cout << "현재 HP: " << status[0] << endl;
			cout << "남은 포션 수: " << hppotioncnt << endl;
		}
		else
		{
			cout << "포션이 부족합니다." << endl;
		}
	}
	void using_mppotion()
	{
		if (mppotioncnt > 0)
		{
			mppotioncnt--;
			status[1] += 20;
			cout << "* MP가 20 증가되었습니다. 포션이 1개 차감됩니다." << endl;
			cout << "현재 MP: " << status[1] << endl;
			cout << "남은 포션 수: " << mppotioncnt << endl;
		}
		else
		{
			cout << "포션이 부족합니다." << endl;
		}
	}
	void upattack()
	{
		status[2] *= 2;
		cout << "* 공격력이 2배로 증가되었습니다." << endl;
		cout << "현재 공격력: " << status[2] << endl;
	}
	void updeff()
	{
		status[3] *= 2;
		cout << "* 방어력이 2배로 증가되었습니다." << endl;
		cout << "현재 방어력: " << status[3] << endl;
	}
	void showstatus()
	{
		cout << "* HP: " << status[0] << ", MP: " << status[1] << ", 공격력: " << status[2] << ", 방어력: " << status[3] << endl;
		cout << "레벨: " << mylevel << " 남은 포션 수: HP/MP " << hppotioncnt << "/" << mppotioncnt << endl;
		cout << "STR: " << status[4] << " DEX: " << status[5] << " INT: " << status[6] << endl;
	}
	void levelup()
	{
		cout << "* 레벨업! HP/MP 포션이 지급됩니다." << endl;
		addPotion(1, &hppotioncnt, &mppotioncnt);
		cout << "남은 HP/MP 포션 수: " << hppotioncnt << "/" << mppotioncnt << endl;
		mylevel++;
		cout << "현재 레벨: " << mylevel<<endl;
		statrand= rand()%3;
		valrand = rand() % 6+1;
		switch (statrand)
		{
		case 0:
			cout << "랜덤하게 STR가 "<<valrand<<"만큼 올랐다."<<endl;
			status[4] += valrand;
			break;
		case 1:
			cout << "랜덤하게 DEX가 " << valrand << "만큼 올랐다." << endl;
			status[5] += valrand;
			break;
		case 2:
			cout << "랜덤하게 INT가 " << valrand << "만큼 올랐다." << endl;
			status[6] += valrand;
			break;
		}

	}
	void setcharacter(int hp, int mp, int attack, int deff)
	{
		status[0] = hp;
		status[1] = mp;
		status[2] = attack;
		status[3] = deff;
	}
	character()
	{
		status = new int[7];
		setPotion(5, &hppotioncnt, &mppotioncnt);
		for (int i = 0; i < 7; i++)
		{
			status[i] = 0;
		}
		mylevel = 1;
		srand((unsigned int)time(NULL));
	}
	~character()
	{
		delete status;
	}
};




int main()
{
	int hpbuffer, mpbuffer, atkbuffer, defbuffer;
	int select=99;
	character thischaracter;
	cout << "HP와 MP를 입력해주세요: ";
	cin >> hpbuffer >> mpbuffer;
	while (hpbuffer <= 50 || mpbuffer <= 50)
	{
		cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요.\n";
		cout << "HP와 MP를 입력해주세요: ";
		cin >> hpbuffer >> mpbuffer;
	}

	cout << "공격력과 방어력을 입력해주세요: ";
	cin >> atkbuffer>> defbuffer;

	while (atkbuffer <= 0 || defbuffer <= 0)
	{
		cout << "공격력이나 방어력의 값이 너무 작습니다. 다시 입력해주세요.\n";
		cout << "공격력과 방어력을 입력해주세요: ";
		cin >> atkbuffer >> defbuffer;
	}

	cout << "* 포션이 지급되었습니다. (HP, MP 포션 각 5개)" << endl;

	thischaracter.setcharacter(hpbuffer, mpbuffer, atkbuffer, defbuffer);


	cout << "=============================================" << endl;
	cout << "<스탯 관리 시스템>" << endl;
	cout << "1. HP UP" << endl;
	cout << "2. MP UP" << endl;
	cout << "3. 공격력 UP" << endl;
	cout << "4. 방어력 UP" << endl;
	cout << "5. 현재 능력치" << endl;
	cout << "6. Level UP" << endl;
	cout << "0. 나가기" << endl;
	
	while (select != 0)
	{
		cout << "번호를 선택해주세요: ";
		cin >> select;
		switch (select) {
		case 1:
			thischaracter.using_hppotion();
			break;
		case 2:
			thischaracter.using_mppotion();
			break;
		case 3:
			thischaracter.upattack();
			break;
		case 4:
			thischaracter.updeff();
			break;
		case 5:
			thischaracter.showstatus();
			break;
		case 6:
			thischaracter.levelup();
			break;
		}
		

	}
	cout << "프로그램을 종료합니다." << endl;


}