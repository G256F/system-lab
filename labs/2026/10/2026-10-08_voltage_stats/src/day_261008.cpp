#include <include/day_261008_voltage_stats.hpp>

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cerr << "使用方式: " << argv[0] << " <输入文件名>" << std::endl;
        return 1;
    }
    std::string inputFileName = argv[1];
    std::string extension = inputFileName.substr(inputFileName.find_last_of(".") + 1);
    if (extension != "csv")
    {
        std::cerr << "输入文件必须是 CSV 格式" << std::endl;
        return 1;
    }

    std::ifstream readFile;
    readFile.open(inputFileName);
    std::vector<double> dataRecords = {};
    if (!readFile.is_open())
    {
        std::cerr << "无法打开文件: " << inputFileName << std::endl;
        return 1;
    }
    // if(readFile.size() == 0)
    // {
    //     std::cerr << "文件为空: " << inputFileName << std::endl;
    //     return 1;
    // }
    std::string data;
    std::getline(readFile, data); // 读取并忽略第一行标题
    std::cout << "读取文件: " << inputFileName << "   数据名称：" << data << std::endl;
    while (std::getline(readFile, data))
    {
        std::unique_ptr<char*> commaPos(new char*);
        if(!data.empty()&&data.back() == '\r') // 处理 Windows 风格的换行符
        {
            data.pop_back();
        }
        dataRecords.push_back(std::strtod(data.c_str(),commaPos.get()));
        if(*commaPos.get() - data.c_str()!= data.size())
        {
            std::cerr << "数据格式错误: " << data << std::endl;
            return 1;
        }
        else
        {
            std::cout << "读取的数据: " << data << std::endl;
        }
    }


    std::cout << "Have results?\t\tMax\t\tMin\t\tAverage" << std::endl;


    VoltageStats stats;

    if (calculateStats(dataRecords, stats))
    {
        std::cout << "Yes\t\t\t"
                    << stats.maxnum << "\t\t"
                    << stats.minnum << "\t\t"
                    << stats.average << std::endl;
    }
    else
    {
        std::cout << "No\t\t\t/\t\t/\t\t/" << std::endl;
    }

    return 0;
}