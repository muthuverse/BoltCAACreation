#ifndef BoltSpecification_H
#define BoltSpecification_H

struct BoltSpecification
{
    const char * size;
    double pitch;
    double threadLength[3];
    double shankDiameterMax;
    double shankDiameterMin;
    double headHeightMax;
    double headHeightMin;
    double acrossFlatsMax;
    double acrossFlatsMin;
};

const BoltSpecification * GetBoltSpecifications(int & count);
int GetBoltLengthBand(double length);
int ResolveBoltThreadLength(const BoltSpecification & bolt, int requestedBand);

#endif
