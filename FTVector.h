#ifndef FTVECTOR_H
#define FTVECTOR_H


class FTVector : public std::vector<Complexe> {
    private :
        static const double PI;

    public :
        FTVector(int N=0);
        FTVector DFT()const;
}


#endif