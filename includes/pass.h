#include <chrono>

class Pass
{
    private:
        int id_;
        int price_;
        std::chrono::sys_days start_date_;
    protected:
        std::chrono::sys_days get_start_date() const;
    public:
        Pass(int id, int price, std::chrono::sys_days start_date);
        virtual bool isValidOn(std::chrono::sys_days date) const = 0;
        virtual ~Pass() = default;
};

