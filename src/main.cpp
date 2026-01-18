#include<SFML/Graphics.hpp>
#include<iostream>
#include"myMath.hpp"
#include<cmath>
#include<thread>
#include<condition_variable>
#include<atomic>

const bool Debug = false;
std::mutex coutMTX;

const unsigned int Width  = 640;
const unsigned int Height = 480;

// shader that processes small area in the sceen
void ShaderTask(sf::Uint8* pixels,int gWidth,int gHeight,int lWidth,int lHeightB,int lHeightE,sf::Time worldTime){
    for(int y = lHeightB;y < lHeightE; y++){
        for(int x = 0;x < lWidth;x++){
            vec2 FC = {float(x),float(gHeight-y)};
            vec4 o = {0,0,0,0};
            vec2 p = {
                (FC.x*2-float(gWidth))/float(gHeight),(FC.y*2-float(gHeight))/float(gHeight)
            };
            // vec2 p = ScalarDivide(VecMinus(ScalarProd(FC,2.0),r),r.y);
            vec2 l = {
                fabsf(0.7-dot(p,p)),
                fabsf(0.7-dot(p,p))
            };
            vec2 v = ScalarDivide(VecProd(p,ScalarMinus(1,l)),0.2);
            float i = 0;
            //(sin(v.xyyx())+1.)*abs(v.x-v.y)
            //v+=cos(v.yx()*i.y+i+t) / i.y+.7;
            //o=tanh(5.*exp(l.x-4.-vec4(-p.y,p.y,2*p.y,0))/o);
            for(;i<8.0;){
                i++;
                v = VecAdd(v,ScalarAdd(ScalarDivide(VecCos(
                    ScalarAdd(VecAdd(ScalarProd(v.yx(),i),vec2(0,i)),worldTime.asSeconds())
                ),i),0.7));
                o = VecAdd(o,ScalarProd(ScalarAdd(VecSin(v.xyyx()),1.0),fabsf(v.x-v.y)*0.2));
            }
            o = VecTanh(VecDivide(ScalarProd(VecExp(ScalarProd(vec4(1,-1,-2,0),p.y)),expf(-4*l.x)),o));
            pixels[y*gWidth*4 + x*4]   = sf::Uint8(o.x*255);
            pixels[y*gWidth*4 + x*4+1] = sf::Uint8(o.y*255);
            pixels[y*gWidth*4 + x*4+2] = sf::Uint8(o.z*255);
            pixels[y*gWidth*4 + x*4+3] = 255;
        }
    }
}

// one thread shader
void ShaderCPU(sf::Uint8* pixels,int width,int height,sf::Time worldTime){
    for(int y = 0;y < height; y++){
        for(int x = 0;x < width;x++){
            vec2 FC = {float(x),float(height-y)};
            vec4 o = {0,0,0,0};
            vec2 p = {
                (FC.x*2-float(width))/float(height),(FC.y*2-float(height))/float(height)
            };
            // vec2 p = ScalarDivide(VecMinus(ScalarProd(FC,2.0),r),r.y);
            vec2 l = {
                fabsf(0.7-dot(p,p)),
                fabsf(0.7-dot(p,p))
            };
            vec2 v = ScalarDivide(VecProd(p,ScalarMinus(1,l)),0.2);
            float i = 0;
            //(sin(v.xyyx())+1.)*abs(v.x-v.y)
            //v+=cos(v.yx()*i.y+i+t) / i.y+.7;
            //o=tanh(5.*exp(l.x-4.-vec4(-p.y,p.y,2*p.y,0))/o);
            for(;i<8.0;){
                i++;
                v = VecAdd(v,ScalarAdd(ScalarDivide(VecCos(
                    ScalarAdd(VecAdd(ScalarProd(v.yx(),i),vec2(0,i)),worldTime.asSeconds())
                ),i),0.7));
                o = VecAdd(o,ScalarProd(ScalarAdd(VecSin(v.xyyx()),1.0),fabsf(v.x-v.y)*0.2));
            }
            o = VecTanh(VecDivide(ScalarProd(VecExp(ScalarProd(vec4(1,-1,-2,0),p.y)),expf(-4*l.x)),o));
            pixels[y*width*4 + x*4]   = sf::Uint8(o.x*255);
            pixels[y*width*4 + x*4+1] = sf::Uint8(o.y*255);
            pixels[y*width*4 + x*4+2] = sf::Uint8(o.z*255);
            pixels[y*width*4 + x*4+3] = 255;
        }
    }
}

struct SyncBarrier {
    public:
    SyncBarrier(int maxT):maxThreads(maxT){}
    void Sync();
    void Barrier();
    private:
    std::atomic_int counter = 0;
    int maxThreads;
};

void SyncBarrier::Sync() {
    this->counter++;
}

void SyncBarrier::Barrier() {
    while(!(this->counter.load() == this->maxThreads)) {
        #ifdef __x86_64__
            __builtin_ia32_pause();
        #else
            std::this_thread::sleep_for(std::chrono::nanoseconds(1));
        #endif
    }
    this->counter.store(0);
}

class StaticThreadPool {
    public:
    StaticThreadPool(int count,sf::Uint8* pixels,int width,int height);
    void StartTasks(sf::Time worldTime);
    void DestroyPool();

    private:
    // cached values
    sf::Uint8* pixels;
    int width, height;
    // not cached
    sf::Time worldTime;

    int countWorkers;
    // 0 if ready to work, countWorkers if all work done
    // and workers sleep
    std::atomic_int counter;
    bool isWorkDone = false;
    bool isWorkersSleep = false;
    bool isDestroyed = false;
    std::condition_variable wakeUp,wakeAll;
    std::mutex wake_mtx,waitT_mtx;
    SyncBarrier sb;
    void worker(int id);
};

StaticThreadPool::StaticThreadPool(int count,sf::Uint8* pixels,int width,int height)
    :sb(count) {
    this->countWorkers = count;
    this->pixels = pixels;
    this->width = width;
    this->height = height;
    this->counter = count;
    for(int i = 0;i < count; ++i){
        if constexpr(Debug){
            std::lock_guard lockCout(coutMTX);
            std::cout << "detach thread " << i << std::endl;
        }
        std::thread th(&StaticThreadPool::worker,this,i);
        th.detach();
    }
}

void StaticThreadPool::StartTasks(sf::Time worldTime) {
    this->sb.Barrier();
    {
        std::lock_guard lock(this->wake_mtx);
        std::lock_guard lock2(this->waitT_mtx);
        if(this->isDestroyed) {
            return;
        }
        this->isWorkersSleep = false;
        this->worldTime = worldTime;
        this->counter = 0;
        this->isWorkDone = false;
    }

    if constexpr(Debug){
        std::lock_guard lockCout(coutMTX);
        std::cout << "Start Tasks" << std::endl; // horses stay at start line
    }
    this->wakeUp.notify_all(); // a shot at the start
    std::unique_lock lock(this->wake_mtx);
    this->wakeUp.wait(lock,[this]{return this->isWorkersSleep;});
    if constexpr(Debug){
        std::lock_guard lockCout(coutMTX);
        std::cout << "End Tasks" << std::endl;
    }
}

void StaticThreadPool::DestroyPool() {
    if constexpr(Debug){
        std::lock_guard lockCout(coutMTX);
        std::cout << "Send signal to destroy pool" << std::endl;
    }
    std::lock_guard lock(this->wake_mtx);
    this->isDestroyed = true;
    this->isWorkersSleep = false;
    this->counter.store(-1);
    this->wakeUp.notify_all();
}

void StaticThreadPool::worker(int id /* for division */){
    int lHeight = this->height/this->countWorkers;
    while(true) {
        if constexpr(Debug){
            std::lock_guard lockCout(coutMTX);
            std::cout << "Begin work " << id << std::endl;
        }
        this->sb.Sync();
        std::unique_lock lock(this->wake_mtx); // horse[id] at start line
        this->wakeUp.wait(lock,[this]{return !this->isWorkersSleep;}); // horse[id] start to run
        lock.unlock();
        if(this->counter == -1){
            if constexpr(Debug){
                std::lock_guard lockCout(coutMTX);
                std::cout << "Im dead " << id << std::endl;
            }
            break;
        }
        if constexpr(Debug){
            std::lock_guard lockCout(coutMTX);
            std::cout << "worker " << id << " is working" << std::endl; // horse[id] is running
        }
        if(id != this->countWorkers-1) {
            ShaderTask(
                this->pixels,this->width,this->height,
                this->width,id*lHeight,(id+1)*lHeight,this->worldTime
            );
        } else {
            ShaderTask(
                this->pixels,this->width,this->height,
                this->width,id*lHeight,this->height,this->worldTime
            );
        }
        
        int count = this->counter.fetch_add(1);
        if constexpr(Debug){
            std::lock_guard lockCout(coutMTX);
            std::cout << count+1 << " works is done (" << id << ")" << std::endl;
        }
        if(count == this->countWorkers-1) { // if horse[id] is last he telling other horses and themself to go to start line
            {
                std::lock_guard lock(this->waitT_mtx);
                std::lock_guard lock2(this->wake_mtx);
                this->isWorkersSleep = true;
                this->isWorkDone = true;
            }
            if constexpr(Debug){
                std::lock_guard lockCout(coutMTX);
                std::cout << "Wake up all" << std::endl;
            }
            this->wakeUp.notify_all(); // send signal to go to the start line
            this->wakeAll.notify_all(); // send signal that all work done
        } else { // if horse[id] is not last he waiting other horses
            if constexpr(Debug){
                std::lock_guard lockCout(coutMTX);
                std::cout << "Im sleep " << id << std::endl;
            }
            std::unique_lock<std::mutex> lock2(this->waitT_mtx);
            // may be here is dead lock since 
            // wakeUp.notify_all() send signal to main thread and
            // other threads didnt have time to wake up and 
            // isWorkDone can be again is false
            this->wakeAll.wait(lock2,[this]{return this->isWorkDone;});
        }
        if constexpr(Debug){
            std::lock_guard lockCout(coutMTX);
            std::cout << "End work " << id << std::endl;
        }
    }
}

int main(int argc,char const *argv[]){
    sf::RenderWindow window{sf::VideoMode(Width,Height),"Black Hole",sf::Style::Default};

    sf::Clock clock;
    sf::Time worldTime;

    sf::Texture surface;
    sf::Uint8* pixels = new sf::Uint8[Width*Height*4];
    surface.create(Width,Height);
    sf::Sprite surfaceSprite{surface};

    int logicalThreadCount = std::thread::hardware_concurrency();
    StaticThreadPool stPool(logicalThreadCount-1,pixels,Width,Height);
    std::cout << "StaticPool is created with " << logicalThreadCount-1 << " threads" << std::endl;
    
    while(window.isOpen()){
        sf::Event event;
        while(window.pollEvent(event)){
            if(event.type == sf::Event::KeyPressed){
                if(event.key.code == sf::Keyboard::Escape){
                    stPool.DestroyPool();
                    window.close();
                }
            }
            if(event.type == sf::Event::Closed){
                stPool.DestroyPool();
                window.close();
            }
        }
        auto dt = clock.restart();
        worldTime += dt;

        std::cout << "time between frames " << dt.asMilliseconds() << "ms" << std::endl;
        stPool.StartTasks(worldTime);
        // ShaderCPU(pixels,Width,Height,worldTime);
        surface.update(pixels);


        window.clear();
        window.draw(surfaceSprite);
        window.display();
    }

    delete[] pixels;


    return EXIT_SUCCESS;
}