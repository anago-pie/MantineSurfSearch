#include <iostream>
#include <vector>
#include "SFMT.h"
#include "calculate.h"

using namespace std;

vector<CourseInfoNode> CourseInfo::course_info;
/*
const uint64_t LOW_WAVE_SAFE_LOSS = 20; //許容する低波1回分のロス
const uint64_t HIGH_WAVE_SAFE_LOSS = 6; //許容する高波1回分のロス

const int def_consume = 1000; //十分に間に合う消費フレーム数の下限

const int search_width=1000000; //探索する消費乱数の幅
const int segment=16; // ハイパー・マスター:16, スーパー:12, ノーマル:8

const int result_width = 10; //良い消費数が見つかった際に一緒に出力する前後フレーム数

vector<uint64_t> wave_length_loss_array(int index, vector<uint64_t>& sfmt_list){
  vector<uint64_t> ret(segment);
  for(int i=0;i<segment;i++){
    if(i%4==0){
      ret[i]=300 - sfmt_list[index+i]%301;
    }
    else if(i%4==2){
      ret[i]=30 - sfmt_list[index+i]%31;
    }
    else{
      ret[i]=0;
    }
  }
  return ret;
}

void calculate(){
  sfmt_t sfmt;
  uint32_t seed;
  cout<<"Use 3DS RNG Tool -> Tool -> Gen7 Main RNG Tool:\nInput Initial SEED 16-decimal : ";
  cin>>hex>>seed;
  sfmt_init_gen_rand(&sfmt, seed);

  for(int i=0;i<def_consume;i++){
    uint64_t trash = sfmt_genrand_uint64(&sfmt); //空消費
    if(i==0){
      cout<<"Initial SFMT:"<<hex<<trash<<"\n";
    }
  }

  vector<uint64_t> sfmt_list(search_width);
  
  for(int i=0;i<search_width;i++){
    sfmt_list[i]=sfmt_genrand_uint64(&sfmt);
  }

  vector<int> good_list;

  for(int i=0;i+segment<search_width;i++){
    vector<uint64_t> loss=wave_length_loss_array(i,sfmt_list);
    bool ok=true;
    for(int i=0;i<segment;i+=4){
      if(loss[i]>LOW_WAVE_SAFE_LOSS){
        ok=false;
      }
    }
    for(int i=2;i<segment;i+=4){
      if(loss[i]>HIGH_WAVE_SAFE_LOSS){
        ok=false;
      }
    }

    if(ok) good_list.push_back(i);
  }


  if(good_list.size()==0){
    cout<<"There is no excelent wave...\n";
  }
  else{
    for(int index:good_list){
      cout<<"--------------------------\n#Consume  #wave_loss\n";
      for(int delta = -result_width;delta<=result_width;delta++){
        if(index+delta<0 || index+delta>search_width) continue;
        if(delta != 0){
          vector<uint64_t> loss = wave_length_loss_array(index+delta, sfmt_list);
          cout<<dec<<def_consume+index+delta<<": [";
          for(int i=0;i<segment;i++){
            cout<<loss[i]<< (i==segment-1 ? "]\n":" ");
          }
        }
        else{
          vector<uint64_t> loss = wave_length_loss_array(index, sfmt_list);
          cout<< "**" << dec<<def_consume+index<<": [";
          for(int i=0;i<segment;i++){
            cout<<loss[i]<< (i==segment-1 ? "]\n":" ");
          }
        }
      }
    }
  }
}

*/


void Calculate::set_initial_seed(uint32_t seed, int search_limit){
  if(last_initial_seed==seed) return;
  last_initial_seed = seed;
  sfmt_list.assign(search_limit+20, 0);
  sfmt_t sfmt;
  sfmt_init_gen_rand(&sfmt, seed);
  for(int i=0;i<search_limit+20;i++){
    sfmt_list[i] = sfmt_genrand_uint64(&sfmt);
  }
  already_got_waveinfo = false;
  return;
}

void Calculate::calculate_waves(Course course_select, int search_limit){
  search_width=search_limit;
  course = course_select;
  if(already_got_waveinfo) return;
  already_got_waveinfo=true;

  for(int i=0;i<search_limit;i++){
    WaveInfo wi;
    for(int j=0;j<CourseInfo::course_info[course_select].low_high_wave_count-1;j++){
      string wave_name;
      uint64_t d;
      if(j%2==0){
        wave_name="low"+to_string(j/2+1);
        d=300-sfmt_list[i+j*2]%301;
      }
      else{
        wave_name="high"+to_string(j/2+1);
        d=30-sfmt_list[i+j*2]%31;
      }
      wi.wave.push_back({wave_name, d});
    }
    result.push_back(wi);
  }
}

WaveInfo* Calculate::get_wave_info(int frame){
  return &result[frame];
}

void CourseInfo::setup_course_info(){
  CourseInfoNode normal,super,hyper,master;
  normal.low_high_wave_count=5;
  normal.low_base_length=240;
  normal.high_base_length=150;

  super.low_high_wave_count=7;
  super.low_base_length=240;
  super.high_base_length=180;

  hyper.low_high_wave_count=9;
  hyper.low_base_length=240;
  hyper.high_base_length=240;

  master.low_high_wave_count=9;
  master.low_base_length=240;
  master.high_base_length=300;

  course_info.push_back(normal);
  course_info.push_back(super);
  course_info.push_back(hyper);
  course_info.push_back(master);
}

int Calculate::get_current_search_width(){
  return search_width;
}