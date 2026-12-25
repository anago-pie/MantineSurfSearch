#ifndef CALCULATE_CPP
#define CALCULATE_CPP

#include <vector>
#include <string>

using namespace std;

enum Course: int{
  Normal=0,Super=1,Hyper=2,Master=3
};

class CourseInfoNode{
public:
  int low_high_wave_count;
  uint64_t low_base_length;
  uint64_t high_base_length;
};

class CourseInfo{
public:
  static vector<CourseInfoNode> course_info;
  static void setup_course_info();
};

class WaveInfo{
public:
  vector<pair<string, uint64_t>> wave;
};

class Calculate{
private:
  uint64_t last_initial_seed=0;
  vector<WaveInfo> result;
  vector<uint64_t> sfmt_list;
  int search_width;
  bool already_got_waveinfo=false;

public:
  Course course;
  void set_initial_seed(uint32_t, int);
  void calculate_waves(Course, int);
  int get_current_search_width();

  WaveInfo* get_wave_info(int);
};

#endif
