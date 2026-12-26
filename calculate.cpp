#include <iostream>
#include <vector>
#include "SFMT.h"
#include "calculate.h"

using namespace std;

vector<CourseInfoNode> CourseInfo::course_info;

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
  result.clear();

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