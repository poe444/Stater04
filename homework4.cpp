#include <iostream>
#include <vector>
#include <string>

// PotionRecipe 클래스: 재료 목록을 vector<string>으로 변경
class PotionRecipe {
public:
    std::string potionName;
    std::vector<std::string> ingredients; // 단일 재료에서 재료 '목록'으로 변경

    // 생성자: 재료 목록을 받아 초기화하도록 수정
    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name), ingredients(ingredients) {
    }
};

// AlchemyWorkshop 클래스: 레시피 목록을 관리
class AlchemyWorkshop {
private:
    std::vector<PotionRecipe> recipes;

public:
    // addRecipe 메서드: 재료 목록(vector)을 매개변수로 받도록 수정
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        recipes.push_back(PotionRecipe(name, ingredients));
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;
    }


    //물약 이름 검색
    void searchPotionName(const std::string& targetPotion) const 
    {
        if (recipes.empty()) {
            std::cout << "아직 등록된 포션이 없습니다." << std::endl;
            return;
        }

            for (size_t i = 0; i < recipes.size(); ++i) 
            {


                if (targetPotion == recipes[i].potionName)
                {

                std::cout << "- 물약 이름: " << recipes[i].potionName << std::endl;
                std::cout << "  > 필요 재료: ";

                for (size_t j = 0; j < recipes[i].ingredients.size(); ++j) {
                    std::cout << recipes[i].ingredients[j];
                    if (j < recipes[i].ingredients.size() - 1) {
                        std::cout << ", ";
                    }
                }
                std::cout << std::endl;
                return;
                }
            }
            std::cout << "해당 이름의 물약을 찾을 수 없습니다." << std::endl;
    }

    //재료 이름 검색
    void searchIngredientName(const std::string& targetIngredient) const 
    {
        if (recipes.empty()) {
            std::cout << "아직 등록된 재료가 없습니다." << std::endl;
            return;
        }

        bool isFound = false;

        for (size_t i = 0; i < recipes.size(); ++i) {

            for (size_t j = 0; j < recipes[i].ingredients.size(); ++j) {

                if (targetIngredient == recipes[i].ingredients[j]) {

                    std::cout << "-재료 이름:" << recipes[i].ingredients[j] << std::endl;
                    std::cout << "-물약 이름:" << recipes[i].potionName << std::endl;

                    isFound = true;

                    break;
                }
            }
        }
        if (!isFound) {
            std::cout << "해당 재료가 포함된 레시피를 찾을 수 없습니다." << std::endl;
        }
        
    }
    // 모든 레시피 출력 메서드
    void displayAllRecipes() const {
        if (recipes.empty()) 
        {
            std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
            return;

        }

        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (size_t i = 0; i < recipes.size(); ++i) {
            std::cout << "- 물약 이름: " << recipes[i].potionName << std::endl;
            std::cout << "  > 필요 재료: ";

            // 재료 목록을 순회하며 출력
            for (size_t j = 0; j < recipes[i].ingredients.size(); ++j) {
                std::cout << recipes[i].ingredients[j];
                // 마지막 재료가 아니면 쉼표로 구분
                if (j < recipes[i].ingredients.size() - 1) {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
        std::cout << "---------------------------\n";
    }
};

int main() {
    AlchemyWorkshop myWorkshop;

    while (true) {
        std::cout << "⚗️ 연금술 공방 관리 시스템" << std::endl;
        std::cout << "1. 레시피 추가" << std::endl;
        std::cout << "2. 모든 레시피 출력" << std::endl;
        std::cout << "3. 종료" << std::endl;
        std::cout << "4. 물약 검색" << std::endl;
        std::cout << "5. 재료 검색" << std::endl;
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        switch (choice)
        {
        case 1:
        {
            std::string name;
            std::cout << "물약 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            // 여러 재료를 입력받기 위한 로직
            std::vector<std::string> ingredients_input;
            std::string ingredient;
            std::cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << std::endl;



            while (true) {
                std::cout << "재료 입력: ";
                std::getline(std::cin, ingredient);

                // 사용자가 '끝'을 입력하면 재료 입력 종료
                if (ingredient == "끝") {
                    break;
                }
                ingredients_input.push_back(ingredient);
            }

            // 입력받은 재료가 하나 이상 있을 때만 레시피 추가
            if (!ingredients_input.empty()) {
                myWorkshop.addRecipe(name, ingredients_input);
            }
            else {
                std::cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << std::endl;
            }
            break;
        }
        case 2:
        {
            myWorkshop.displayAllRecipes();
            break;
        };

        case 3:
            {
                  std::cout << "공방 문을 닫습니다..." << std::endl;
                 return 0;
            }

        case 4:
        {
            std::string potionName;
            std::cout << "물약 입력: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, potionName);
            myWorkshop.searchPotionName(potionName);
            break;
        }

        case 5:
            std::string ingredients;
            std::cout << "재료 입력: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, ingredients);
            myWorkshop.searchIngredientName(ingredients);
            break;
        }
    }
    return 0;
}