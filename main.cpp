#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <queue>
#include <string>
#include <iomanip>

std::vector<std::vector<int>> create_matrix(size_t n,int prob,bool weighted,bool directed){
    std::vector<std::vector<int>> matrix(n,std::vector<int>(n,0));

    for(size_t i=0;i<n;i++){
        for(size_t j=0;j<n;j++){
            if(i==j) continue;
            if(!directed && j<i) continue;

            if(rand()%100<prob){
                int weight=1;
                if(weighted) weight=rand()%9+1;

                matrix[i][j]=weight;
                if(!directed) matrix[j][i]=weight;
            }
        }
    }
    return matrix;
}

void print_matrix(const std::vector<std::vector<int>>& matrix){
    for(size_t i=0;i<matrix.size();i++){
        for(size_t j=0;j<matrix.size();j++){
            std::cout<<std::setw(5)<<matrix[i][j];
        }
        std::cout<<"\n";
    }
}

void BFSD(const std::vector<std::vector<int>>& matrix,std::vector<int>& DIST,size_t start,bool show){
    std::queue<size_t> Q;
    Q.push(start);
    DIST[start]=0;

    while(!Q.empty()){
        size_t v=Q.front();
        Q.pop();
        if(show) std::cout<<v+1<<" ";

        for(size_t i=0;i<matrix.size();i++){
            if(matrix[v][i]>0){
                int distance=DIST[v]+matrix[v][i];

                // Если нашли более короткий путь, проверяем соседей заново.
                if(DIST[i]==-1 || distance<DIST[i]){
                    DIST[i]=distance;
                    Q.push(i);
                }
            }
        }
    }
}

void graph_info(const std::vector<std::vector<int>>& distances){
    size_t n=distances.size();
    std::vector<int> ecc(n,0);

    // Эксцентриситет вершины равен максимуму в её строке.
    for(size_t i=0;i<n;i++){
        for(size_t j=0;j<n;j++){
            if(distances[i][j]==-1){
                std::cout<<"Из вершины "<<i+1<<" нельзя попасть в вершину "<<j+1<<"\n";
                std::cout<<"По методичке характеристики считаем только при достижимости всех пар\n";
                return;
            }
            if(distances[i][j]>ecc[i]) ecc[i]=distances[i][j];
        }
    }

    int radius=ecc[0];
    int diameter=ecc[0];
    std::cout<<"\nВершина  Эксцентриситет\n";
    for(size_t i=0;i<n;i++){
        std::cout<<i+1<<"        "<<ecc[i]<<"\n";
        if(ecc[i]<radius) radius=ecc[i];
        if(ecc[i]>diameter) diameter=ecc[i];
    }

    std::cout<<"\nРадиус: "<<radius<<"\nДиаметр: "<<diameter;
    std::cout<<"\nЦентральные вершины: ";
    for(size_t i=0;i<n;i++){
        if(ecc[i]==radius) std::cout<<i+1<<" ";
    }

    std::cout<<"\nПериферийные вершины: ";
    for(size_t i=0;i<n;i++){
        if(ecc[i]==diameter) std::cout<<i+1<<" ";
    }
    std::cout<<"\n";
}

int main(int argc,char* argv[]){
    srand(time(nullptr));

    std::string weighted,directed;
    if(argc==3){
        weighted=argv[1];
        directed=argv[2];
    }else if(argc==1){
        std::cout<<"Взвешенный граф (1-да,0-нет): ";
        std::cin>>weighted;
        std::cout<<"Ориентированный граф (1-да,-нет): ";
        std::cin>>directed;
    }else{
        std::cout<<"Запуск: "<<argv[0]<<" <взвешенный 0/1> <ориентированный 0/1>\n";
        return 1;
    }

    if((weighted!="0" && weighted!="1") || (directed!="0" && directed!="1")){
        std::cout<<"Тип графа задаётся числами 0 или 1\n";
        return 1;
    }

    int n,prob,start;
    std::cout<<"Введите количество вершин: ";
    if(!(std::cin>>n) || n<=0){
        std::cout<<"Неверный размер графа\n";
        return 1;
    }
    std::cout<<"Введите вероятность ребра от 0 до 100: ";
    if(!(std::cin>>prob) || prob<0 || prob>100){
        std::cout<<"Неверная вероятность\n";
        return 1;
    }

    auto matrix=create_matrix(n,prob,weighted=="1",directed=="1");
    std::cout<<"\nМатрица смежности:\n";
    print_matrix(matrix);

    std::cout<<"Введите начальную вершину от 1 до "<<n<<": ";
    if(!(std::cin>>start) || start<1 || start>n){
        std::cout<<"Неверный номер вершины\n";
        return 1;
    }

    // В каждой строке храним расстояния от одной вершины до всех остальных.
    std::vector<std::vector<int>> distances(n,std::vector<int>(n,-1));
    std::cout<<"\nПорядок извлечения из очереди для вершины "<<start<<": ";
    for(int i=0;i<n;i++){
        BFSD(matrix,distances[i],i,i==start-1);
    }

    std::cout<<"\nРасстояния от вершины "<<start<<" (-1 означает, что пути нет):\n";
    for(int i=0;i<n;i++){
        std::cout<<start<<" -> "<<i+1<<" = "<<distances[start-1][i]<<"\n";
    }

    std::cout<<"\nМатрица расстояний:\n";
    print_matrix(distances);
    graph_info(distances);
    return 0;
}