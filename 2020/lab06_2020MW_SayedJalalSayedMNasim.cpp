#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;


class ConfigFileError : public exception
{
  public:
    const char * what() const throw()
    {
      return "Configuration file is badly formed";
    }
};



class ConfigFileMissingKey: public ConfigFileError
{
public:
    const char* what() const throw()
    {
        return "missing Key";
    }
};

class ConfigFileBadKey : public ConfigFileError
{
public:
    const char* what() const throw()
    {
        return "Bad Key specifiction";
    }
};

class ConfigFileMissingSeparator : public ConfigFileError
{
public:
    const char* what() const throw()
    {
        return "Missing separator";
    }
    
};

class ConfigFile
{
private:
    bool contains_separator(string line, char sep='=')
    {
        
        for(int i=0; i<line.length(); i++)
        {
            if(line[i]==sep)
            {
                return true;
            }
        }
        return false;
               
            
    }
    
    bool is_name_valid(string name)
    {
        if(name[0]=='=')
        {
            return true;
        }
        if (!(isalpha(name[0])) || name[0] == '_')
        {
            return false;
        }
        return true;
    }
    // not trigger
    bool is_comment(string line)
    {
        if(line[0]==';')
        {
            return true;
        }
        return false;
    }
    
    bool is_missing_key(string line)
    {
        if(line[0]=='=')
        {
            return true;
        }
        return false;
    }
    
public:
    bool load(string filename)
    {
       string line;     // stores a line of text from the file
       
       // code to read lines of text from a file
       ifstream fin;    // don't forget to include fstream
       fin.open(filename);
       while (getline(fin, line))
       {
           
         // at this point, line contains a line of text from the file

         // remember to check for comments and blank lines -- these
         // should not trigger exceptions
         // one exception check
        if(!is_comment(line))
        {
            if(!line.empty())
            {
                if (!is_name_valid(line))
                {
                    throw ConfigFileBadKey();
                }
                
                if(is_missing_key(line))
                {
                    throw ConfigFileMissingKey();
                }
                if(!contains_separator(line))
                {
                    throw ConfigFileMissingSeparator();
                }
            }

        }
        
         // throw the other exceptions calling the exceptions defined earlier
       }
       fin.close();

       return true;
    }
    
    
};



int main()
{
  ConfigFile config;

  try
  {
    if (config.load("config.ini"))
      cout << "Config file verified" << endl;
  }
  catch (ConfigFileMissingKey & ex)
  {
    cerr << ex.what() << endl;
  }
    catch (ConfigFileBadKey & ex)
    {
      cerr << ex.what() << endl;
    }
    catch (ConfigFileMissingSeparator & ex)
    {
      cerr << ex.what() << endl;
    }
    catch(...)
    {
        cerr<<"unknown error"<<endl;
    }

  // add more exception handlers for all exceptions
  // also add a catch-all handler

  return 0;
}



