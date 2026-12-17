#include <iostream>
#include <vector>
#include <chrono>
#include <cstdint>

struct ParticleAoS
{
    double x, y, z;
    double vx, vy, vz;
    int32_t cellId, speciesId;
    double mass, diameter;
    double rotEnergy, vibEnergy;
    uint64_t rngState;
};


struct ParticleSoA
{
    std::vector<double> x, y, z;
    std::vector<double> vx, vy, vz;
    std::vector<int32_t> cellId, speciesId;
    std::vector<double> mass,diameter;
    std::vector<double> rotEnergy, vibEnergy;
    std::vector<uint64_t> rngState;

    explicit ParticleSoA(size_t n):
    x(n, 0.0), y(n, 0.0), z(n, 0.0),
    vx(n, 1.0), vy(n, 2.0), vz(n, 3.0),
    cellId(n, 0), speciesId(n, 0), 
    mass(n, 0), diameter(n, 0), 
    rotEnergy(n, 0), vibEnergy(n, 0),
    rngState(n, 0) 
    {}
};

void MoveParticleWithSoA(ParticleSoA &soa, double dt)
{
    for(size_t i = 0; i < soa.x.size(); ++i)
    {
        soa.x[i] += dt * soa.vx[i];
        soa.y[i] += dt * soa.vy[i];
        soa.z[i] += dt * soa.vz[i];
    }
}

void MoveParticleWithAoS(std::vector<ParticleAoS>&aos, double dt)
{
    for(size_t i = 0; i < aos.size(); ++i)
    {
        aos[i].x += aos[i].vx * dt;
        aos[i].y += aos[i].vy * dt;
        aos[i].z += aos[i].vz * dt;
    }
}

int main()
{
    size_t N = 2000000; 
    double dt = 1e-10;
    int32_t timestep = 30;

    ParticleSoA soa(N);
    auto t0 = std::chrono::steady_clock::now();
    for(int32_t i = 0; i < timestep; ++i)
    {
        MoveParticleWithSoA(soa, dt);
    }
    auto t1 = std::chrono::steady_clock::now();

    std::vector<ParticleAoS> aos(N);
    for(size_t i = 0; i < N; ++i)
    {
        aos[i].x = 0; aos[i].y = 0; aos[i].z = 0;
        aos[i].vx = 1.0; aos[i].vy = 2.0; aos[i].vz = 3.0;
        aos[i].mass = 0; aos[i].diameter = 0; 
        aos[i].cellId = 0; aos[i].speciesId = 0;
        aos[i].rotEnergy = 0; aos[i].vibEnergy = 0;
        aos[i].rngState = 0;
    }
    auto t3 = std::chrono::steady_clock::now();
    for(int32_t i = 0; i < timestep; ++i)
    {
        MoveParticleWithAoS(aos, dt);
    }
    auto t4 = std::chrono::steady_clock::now();

    double ms_SoA = std::chrono::duration<double, std::milli>(t1 - t0).count();
    double ms_AoS = std::chrono::duration<double, std::milli>(t4 - t3).count();
    std::cout << "SoA_time  :" << ms_SoA << "ms" <<std::endl;
    std::cout << "AoS_time  :" << ms_AoS << "ms" <<std::endl;
    std::cout << "accelerate adds :" << ms_AoS / ms_SoA << std::endl;

    std::cout << "soa.x[i] : " << soa.x[1] << std::endl;
    std::cout << "aos[i].x : " << aos[1].x << std::endl;
    if(soa.x[1] == aos[1].x)
    {
        std::cout << "pass the test!!!" << std::endl;
    }

    return 0;
}
