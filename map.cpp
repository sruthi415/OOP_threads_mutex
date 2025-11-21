#include <iostream>
#include <chrono>
#include <map>
#include <unordered_map>

using std::map;
using std::unordered_map;

using std::cout;
using std::endl;
//using std::chrono;

const long LASTNUM=10000000;

void TestUnorderedMap(long max){
  unordered_map<long,int> countMap;

  for(long i=0; i < max; i++){
    countMap[i]=1;
  }

  //  cout << max << " " << countMap[max-1] << endl;
}

void TestMap(long max){
  map<long,int> countMap;

  for(long i=0; i < max; i++){
    countMap[i]=1;
    //    countMap.insert(std::make_pair(i,1));
  }
  //  cout << max << " " << countMap[max-1] << endl;

}

void TraverseMap(long max){
  map<long,int> countMap;

  for(long i=0; i < max; i++){
    countMap[i]=1;
  }

  cout << "Map: " << endl;
  for(auto p: countMap){
    cout << p.first << ":" << p.second << endl;
  }
}

void TraverseUnorderedMap(long max){
  unordered_map<long,int> countMap;

  for(long i=0; i < max; i++){
    countMap[i]=1;
  }

  cout << "Unorderedmap: " << endl;
  for(auto p: countMap){
    cout << p.first << ":" << p.second << endl;
  }
}

void TimeBothMapTypes(){

  /*****
     This code inserts num entries into a map and an unordered map
     and observes the total time, and time per entry. It repeats this
     for different values of num to see trends in insertion time per entry.
  *****/
  
  for(long num=1024; num <= LASTNUM; num *= 2){
    std::chrono::steady_clock::time_point t1 = std::chrono::steady_clock::now();
    TestMap(num);
    std::chrono::steady_clock::time_point t2 = std::chrono::steady_clock::now();
    TestUnorderedMap(num);
    std::chrono::steady_clock::time_point t3 = std::chrono::steady_clock::now();
  
    double duration1 = std::chrono::duration_cast<std::chrono::microseconds>( t2 - t1 ).count();
    double duration2 = std::chrono::duration_cast<std::chrono::microseconds>( t3 - t2 ).count();
    std::cout << "Num: " << num
	      << " Map:  " << duration1
	      << " UnorderedMap: " << duration2
	      << " PerElemMap: " << duration1/(double) num 
      	      << " PerElemUnorderedMap: " << duration2/(double) num 
	      << " Ratio: " << duration1/(double) duration2
      	      << std::endl;
  }
}

int main(){
  // Map: Keys are in order when printed; sorting by key is easy.
  //TraverseMap(100);

  //Unordered Map: Keys are not in order when printed. sorting by key will take work.
  //TraverseUnorderedMap(100);
  
  TimeBothMapTypes();
}