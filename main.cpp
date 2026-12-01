#include <iostream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;
using namespace std;

enum class Category{
    Images,
    Documents,
    Audio,
    Videos,
    Archives,
    Unknown,
    Folder
};

Category getCategory(const fs::path& path ){
                if(fs::is_directory(path)){
                    return Category::Folder;
                }
                else if (fs::is_regular_file(path)) {

                const auto extension = path.extension();
                if(extension == ".jpg" || extension == ".png" || extension == ".jpeg"){
                    return Category::Images;
                }
                else if(extension == ".pdf" || extension == ".docx" || extension == ".txt"){
                   return Category::Documents;
                }
                else if(extension == ".mp3" || extension == ".wav" || extension == ".flac"){
                    return Category::Audio;
                }
                else if(extension == ".mp4" || extension == ".mkv" || extension == ".avi"){
                    return Category::Videos;
                }
                else if(extension == ".7z" || extension == ".rar" || extension == ".zip") {
                    return Category::Archives;
                }
                else{
                    return Category::Unknown;
                }
            }
        else{
           return Category::Unknown;
        }
}
int main(){
    int option;
    cout << "=================================" << "\n";
    cout << "         FILE ORGANIZER" << "\n";
    cout << "\n";
    cout << "Welcome to File Organizer!" << "\n";
    cout << "\n";
    cout << "[1] Scan Downloads folder" << "\n";
    cout << "[2] Organize files" << "\n";
    cout << "[3] Exit" << "\n";
    cout << "Select an Option: ";
    cin >> option;

    if(option == 1){
        const fs::path folder = fs::path(getenv("HOME") ? getenv("HOME") : ".") / "Downloads";
        int filesCount = 0;
        int foldersCount = 0;
        int categoryCounts[7] = {0};

        cout << "Scanning folder: Downloads..." << "\n";

        if(fs::exists(folder) && fs::is_directory(folder)){
            for(const auto& entry : fs::directory_iterator(folder)){
                Category category = getCategory(entry.path());
                if(category == Category::Folder){
                    ++foldersCount;
                }
                else{
                    ++filesCount;
                }
                ++categoryCounts[static_cast<int>(category)];
            }

            cout << "\n";
            cout << "Scan completed successfully!" << "\n";
            cout << "\n";
            cout << "Files found: " << filesCount << "\n";
            cout << "Directories found: " << foldersCount << "\n";
            cout << "Images: " << categoryCounts[static_cast<int>(Category::Images)] << "\n";
            cout << "Documents: " << categoryCounts[static_cast<int>(Category::Documents)] << "\n";
            cout << "Audio: " << categoryCounts[static_cast<int>(Category::Audio)] << "\n";
            cout << "Videos: " << categoryCounts[static_cast<int>(Category::Videos)] << "\n";
            cout << "Archives: " << categoryCounts[static_cast<int>(Category::Archives)] << "\n";
            cout << "Unknown: " << categoryCounts[static_cast<int>(Category::Unknown)] << "\n";
        }
        else{
            cout << "Downloads folder was not found." << "\n";
        }
    }
    else if(option == 3){
        return 0;
    }

    return 0;
}