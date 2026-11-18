#ifndef H_SOURCE
#define H_SOURCE

class Source {
  public:
    virtual ~Source() = 0;
    virtual bool Poll() = 0;
};

#endif // !H_SOURCE
