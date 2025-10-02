/*  Graph.h
    -------------------------------------------------------------
    A lightweight interface for producing publication-quality plots 
    from C++ using LaTeX (TikZ/PGFPlots).

    Overview:
    - Provides a Graph class for MATLAB-like plotting.
    - Relies on pgfplots2() to generate a .tex file and run pdflatex.
    - Each call to Graph::plot() adds a curve to the figure.

    Workflow:
    1. Create a Graph object, specifying (i) filename (.tex) and 
       (ii) (optional) axis type (linear, semi-log, or log-log)
       - Axis types: the code uses enum class named AxisType. 
                     "linear" by default. The available options are
            o AxisType::Linear        \begin{axis} ... \end{axis}
            o AxisType::SemiLogX      \begin{semilogxaxis} ... \end{semilogxaxis}
            o AxisType::SemiLogY      \begin{semilogyaxis} ... \end{semilogyaxis}
            o AxisType::LogLog        \begin{loglogaxis} ... \end{loglogaxis}
       - One can specify the labels and limits of each axis:
            o Axis labels: call setLabels({"xlabel", "ylabel", "zlabel"}) 
                           {"$x$", "$y$", "$z$"} by default
            o Axis limits: call setXLimits, setYLimit, setZLimit
                           also optional, "auto" by default
            o (for 3D plot) View: call setView(azimuth, elevation)
       - Also the title of a plot:
            o Call setTitle

    2. Call plot() with a (i) data file, (ii) column indices, (iii) legend text, 
       and (iii) (optional) pgfplots styles.
       - pgfplots styles: \addplot["arguments for here"] table ...

    3. On the first call (newFigure = true), a new .tex file is created.
       Subsequent calls append plots to the same figure.
    
    4. After each call, pdflatex is invoked to generate a PDF.

    Example:
        #include "Graph.h"

        int main() {
            Graph fig("basis_plot");
                fig.setLabels({"$\\xi$", "$N_i(x)$"});
                fig.setXLimits({0.0,5.0}); 

            // First plot initializes figure
            fig.plot("Bspline_basis.csv", {0,1}, "N1", "no markers", true);

            // Additional plots append to same figure
            fig.plot("Bspline_basis.csv", {0,2}, "N2", "no markers");
            fig.plot("Bspline_basis.csv", {0,3}, "N3", "no markers");

            // 3D plot example: 
            Graph fig2("2D_Bspline_Basis_view");
                fig2.setView(0.0, 90.0);
                fig2.setLabels({"$\\xi$", "$\\eta$", "$N(\\xi,\\eta)$"});
                fig2.setZLimits({0.0});
                fig2.setTitle("Basis Function");
                fig2.plot3("Bspline_basis_2D_p_2_q_1.csv",{0,1,6}, 
                           "", "surf", true);
        }

    Requirements:
    - TeX distribution installed (pdflatex available in PATH).
    - Data stored in CSV format (comma-separated).
    - pgfplots and pgfplots.colorbrewer LaTeX packages installed.

    Notes:
    - Legend text is optional; omit to plot without legend entry.
    - Axis labels and limits are set once per figure (mode=1).
    - By default, plots cycle through ColorBrewer "Set1" palette.
    - Intermediate .aux/.log files are produced by pdflatex.

    Author: dominickim
    Date:   Oct-2-2025
    -------------------------------------------------------------
*/

#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <iostream>
#include <algorithm>

// Forward definition for enum class to specify the axis type and the function
// to cast the AxisType object to a string object.
enum class AxisType { Linear, SemiLogX, SemiLogY, LogLog };
inline std::string AxisTypeString (AxisType type);

// Forward declaration for function to plot 2D graphs
void pgfplots2(                 
    int,                        // mode: 1-create new, 2-append
    AxisType,                   // AxisType enum class 
    const std::string&,         // file name
    const std::string&,         // data direction
    const std::vector<int>&,    // {x,y} of the data: first col/row index = 0
    const std::string&,         // title
    const std::string&,         // legend 
    const std::string&,         // plot modifier \addplot[*this]
    const std::vector<std::string>&,    // axis labels {xlabel, ylabel}
    const std::vector<double>&,         // x axis limit {xmin, xmax}
    const std::vector<double>&          // y axis limit {ymin, ymax}
);

// Forward declaration for function to plot 3D graphs
void pgfplots3(                 
    int,                        // mode: 1-create new, 2-append
    const std::string&,         // file name
    const std::string&,         // data direction
    const std::vector<int>&,    // {x,y,z} of the data: first col/row index = 0
    const std::string&,         // title 
    const std::string&,         // plot modifier \addplot[*this]
    const std::vector<std::string>&,    // axis labels {xlabel, ylabel}
    const std::vector<double>&,         // x axis limit {xmin, xmax}
    const std::vector<double>&,         // y axis limit {ymin, ymax}
    const std::vector<double>&,         // z axis limit {zmin, zmax}
    const std::string&,         // plot style (mesh, surf, contour, ...)
    const std::vector<double>&          // view option
);

// Clean up auxiliary LaTeX files (keep .tex and .pdf)
void Clean_up_aux(const std::string&);

class Graph {
public: 
    // constructors
    Graph(const std::string& fname, AxisType type = AxisType::Linear)
        : filename(fname), axisType(type) {}
    
    // setters
    void setLabels(const std::vector<std::string>& lbls) { labels = lbls; }
    void setXLimits(const std::vector<double>& lims) { Xlimits = lims; }
    void setYLimits(const std::vector<double>& lims) { Ylimits = lims; }
    void setZLimits(const std::vector<double>& lims) { Zlimits = lims; }
    void setView(double azimuth, double elevation) { 
        view = {azimuth, elevation};
    }
    void setTitle(const std::string& ttl) { title = ttl; }
    void setAxisType(AxisType type) { axisType = type; }
    
    // implementation: member function plot to call pgfplots2
    void plot ( const std::string& dataFile,
                const std::vector<int>& dataLoc,
                const std::string& legend = "",
                const std::string& types = "",
                bool newFigure = false ) const {
        int mode = newFigure ? 1 : 2;
        pgfplots2(mode, axisType, filename, dataFile, dataLoc, title, legend, types, labels, Xlimits, Ylimits);
    }
    // implementation: member function plot to call pgfplots3
    void plot3 ( const std::string& dataFile,
                const std::vector<int>& dataLoc,
                const std::string& types = "",
                const std::string& plotStyle = "",
                bool newFigure = false ) const {
        int mode = newFigure ? 1 : 2;
        pgfplots3(mode, filename, dataFile, dataLoc, title, types, labels, Xlimits, Ylimits, Zlimits,
                    plotStyle, view);
    }
private:
    std::string filename;
    std::vector<std::string> labels = {"$x$", "$y$", "$z$"};
    std::vector<double> Xlimits;
    std::vector<double> Ylimits;
    std::vector<double> Zlimits;
    std::vector<double> view;
    std::string title = "";
    AxisType axisType;
};


void pgfplots2(int mode, AxisType axisType,
              const std::string& filename, const std::string& dataFile,
              const std::vector<int>& dataLoc, 
              const std::string& title, const std::string& legend, 
              const std::string& types, 
              const std::vector<std::string>& labels,  // optional
              const std::vector<double>& xlimits,      // optional
              const std::vector<double>& ylimits       // optional
            )
{
    std::string dir = filename + ".tex";    // create a .tex file name
    std::ofstream outputFile;               // declare the output file ofstream

    // Document end statements (to be removed and added)
    std::string endTikz = "\\end{tikzpicture}";
    std::string endDoc = "\\end{document}";

    std::string Axis = AxisTypeString(axisType);
    std::string endAxis = "\\end{" + Axis + "}";
    std::string begAxis = "\\begin{" + Axis + "}";  // \begin{axis type}

    /*
        Call to mode 2 (append an additional plot)
        To add a new plot to an existing graph .tex file needs to be 
        preprocessed so that existing \end{tikzpicture} and \end{document}
        should be erased first        
    */
    if (mode == 2) {    
        // 1. read existing content into memory
        std::ifstream temp(dir);    // temporary ifstream to read
        std::stringstream buffer;   // temporary sstream to store 
        buffer << temp.rdbuf();
        temp.close();

        // 2. store the contents in sstream to string object fileContent
        std::string fileContent = buffer.str();
        // 2-1. find the locations of the end statements and erased them 
        size_t loc_endTikz = fileContent.find(endTikz); // /end{tikzpicture}
        if (loc_endTikz != std::string::npos)
            fileContent.erase(loc_endTikz, endTikz.length());
        size_t loc_endDoc = fileContent.find(endDoc);   // /end{document}
        if (loc_endDoc != std::string::npos)
            fileContent.erase(loc_endDoc, endDoc.length());
        size_t loc_endAxis = fileContent.find(endAxis); // /end{axis}
        if (loc_endAxis != std::string::npos)
            fileContent.erase(loc_endAxis, endAxis.length());
                        
        // 3. Rewrite the file with the modified content
        outputFile.open(dir, std::ofstream::trunc);
        outputFile << fileContent;
    }

    /*
        Call to mode 1 (create a new .tex file in {standalone} class)
        This creates a new .tex file to generate a single graph. 
    */
    if (mode == 1) { 
        outputFile.open(dir);       // open file in default mode (trunc)
        
        outputFile << "\\documentclass[preview]{standalone} \n"     // document preambles
                   << "\\usepackage{pgfplots} \n"
                   << "\\pgfplotsset{compat=1.18} \n"
                   << "\\usetikzlibrary{pgfplots.colorbrewer} \n"   // for automatic color cycle
                   << "\\begin{document} \n"
                   // PGFPLOT BODY STARTS FROM HERE:
                   << "\\begin{tikzpicture} \n"
                   << begAxis
                   << "\n [width = 12cm, height = 10cm,\n";
        if (!labels.empty()) {  // if the argument was nonempty
            outputFile  << "xlabel= {" << labels[0] << "}," 
                        << "ylabel= {" << labels[1] << "},\n";
        } else {                // if the argument was empty, set it as default
            outputFile  << "xlabel= {$x$}," 
                        << "ylabel= {$y$},\n";
        }

        if (!title.empty())
            outputFile << "title= {" << title << "},\n";

        if (!xlimits.empty()) {  // to create the axis limit statements
            std::vector<std::string> limitList = {"xmin = ", "xmax = "};

            for (size_t i = 0; i < xlimits.size(); ++i) {
                // set the axis limits as much as provided
                outputFile  << limitList[i] << xlimits[i] << ", ";
            } 
            outputFile << "\n";
        }
        if (!ylimits.empty()) {  // to create the axis limit statements
            std::vector<std::string> limitList = {"ymin = ", "ymax = "};

            for (size_t i = 0; i < ylimits.size(); ++i) {
                // set the axis limits as much as provided
                outputFile  << limitList[i] << ylimits[i] << ", ";
            } 
            outputFile << "\n";
        }
        outputFile << "legend style={at={(1.2,1), anchor=north west}},\n"
                   << "grid = major, \n"
                   << "cycle list/Set1, \n"     // See options https://tikz.dev/pgfplots/libs-colorbrewer
                   << "] \n";        
    }
    
    // Consruct a \addplot command
    std::string addplot = "\\addplot+[" + types;
    if (legend.empty()) { addplot += ", forget plot"; }
    addplot += "] table [x index = " + std::to_string(dataLoc[0])
                + ", y index = " + std::to_string(dataLoc[1])
                + ", col sep = comma] {" + dataFile + "};";
    if (!legend.empty()) { addplot += "\n \\addlegendentry{" + legend + "};"; }

    outputFile << addplot << "\n"   // \addplot
               << endAxis << "\n"   // \end{axis}
               << endTikz << "\n"   // \end{tikzpicture}
               << endDoc;           // \end{document}
    outputFile.close();

    std::string cmd = "pdflatex -interaction=nonstopmode \"" + dir + "\" > pdflatex.log 2>&1";
    
    int result = system(cmd.c_str());

    if (result == 0)
        std::cout << "Compilation successful. Check " << filename << ".pdf\n";
    else
        std::cout << "Compilation failed.\n";

    Clean_up_aux(filename);    
    // // Clean up auxiliary files (keep .tex and .pdf)
    // std::vector<std::string> auxFiles = {
    //     filename + ".aux",
    //     filename + ".log",
    //     filename + ".out",
    //     filename + ".toc"
    // };

    // for (const auto& f : auxFiles) {
    //     std::remove(f.c_str());  // C standard library function
    // }
}

inline std::string AxisTypeString (AxisType type) {
    switch (type) {
        case AxisType::Linear:      return "axis";
        case AxisType::SemiLogX:    return "semilogxaxis";
        case AxisType::SemiLogY:    return "semilogyaxis";
        case AxisType::LogLog:      return "loglogaxis";
    }
    return "axis";  // fallback
}

void pgfplots3(int mode,
              const std::string& filename, const std::string& dataFile,
              const std::vector<int>& dataLoc, const std::string& title, 
              const std::string& types, 
              const std::vector<std::string>& labels,  // optional
              const std::vector<double>& xlimits,      // optional
              const std::vector<double>& ylimits,      // optional
              const std::vector<double>& zlimits,      // optional
              const std::string& plotStyle, 
              const std::vector<double>& view
            )
{
    std::string dir = filename + ".tex";    // create a .tex file name
    std::ofstream outputFile;               // declare the output file ofstream

    // Document end statements (to be removed and added)
    std::string endTikz = "\\end{tikzpicture}";
    std::string endDoc = "\\end{document}";
    std::string endAxis = "\\end{axis}";
    std::string begAxis = "\\begin{axis}";  // \begin{axis type}

    /*
        Call to mode 2 (append an additional plot)
        To add a new plot to an existing graph .tex file needs to be 
        preprocessed so that existing \end{tikzpicture} and \end{document}
        should be erased first        
    */
    if (mode == 2) {    
        // 1. read existing content into memory
        std::ifstream temp(dir);    // temporary ifstream to read
        std::stringstream buffer;   // temporary sstream to store 
        buffer << temp.rdbuf();
        temp.close();

        // 2. store the contents in sstream to string object fileContent
        std::string fileContent = buffer.str();
        // 2-1. find the locations of the end statements and erased them 
        size_t loc_endTikz = fileContent.find(endTikz); // /end{tikzpicture}
        if (loc_endTikz != std::string::npos)
            fileContent.erase(loc_endTikz, endTikz.length());
        size_t loc_endDoc = fileContent.find(endDoc);   // /end{document}
        if (loc_endDoc != std::string::npos)
            fileContent.erase(loc_endDoc, endDoc.length());
        size_t loc_endAxis = fileContent.find(endAxis); // /end{axis}
        if (loc_endAxis != std::string::npos)
            fileContent.erase(loc_endAxis, endAxis.length());
                        
        // 3. Rewrite the file with the modified content
        outputFile.open(dir, std::ofstream::trunc);
        outputFile << fileContent;
    }

    /*
        Call to mode 1 (create a new .tex file in {standalone} class)
        This creates a new .tex file to generate a single graph. 
    */
    if (mode == 1) { 
        outputFile.open(dir);       // open file in default mode (trunc)
        
        outputFile << "\\documentclass[preview]{standalone} \n"     // document preambles
                   << "\\usepackage{pgfplots} \n"
                   << "\\pgfplotsset{compat=1.18} \n"
                   << "\\usetikzlibrary{pgfplots.colorbrewer} \n"   // for automatic color cycle
                   << "\\begin{document} \n"
                   // PGFPLOT BODY STARTS FROM HERE:
                   << "\\begin{tikzpicture} \n"
                   << begAxis
                   << "\n [width = 12cm, height = 10cm,\n";
        if (!title.empty())
            outputFile << "title= {" << title << "},\n";
            
        // for surface plot, put a horizontal colorbar
        if (plotStyle == "surf") { 
            outputFile  << "colorbar horizontal,\n"
                        << "colormap/jet,\n";
        }
        if (!labels.empty()) {  // if the argument was nonempty
            outputFile  << "xlabel= {" << labels[0] << "}," 
                        << "ylabel= {" << labels[1] << "},"
                        << "zlabel= {" << labels[2] << "},\n";
        } else {                // if the argument was empty, set it as default
            outputFile  << "xlabel= {$x$}," 
                        << "ylabel= {$y$},"
                        << "zlabel= {$z$},\n";
        }

        if (!xlimits.empty()) {  // to create the axis limit statements
            std::vector<std::string> limitList = {"xmin = ", "xmax = "};

            for (size_t i = 0; i < xlimits.size(); ++i) {
                // set the axis limits as much as provided
                outputFile  << limitList[i] << xlimits[i] << ", ";
            } 
            outputFile << "\n";
        }
        if (!ylimits.empty()) {  // to create the axis limit statements
            std::vector<std::string> limitList = {"ymin = ", "ymax = "};

            for (size_t i = 0; i < ylimits.size(); ++i) {
                // set the axis limits as much as provided
                outputFile  << limitList[i] << ylimits[i] << ", ";
            } 
            outputFile << "\n";
        }
        if (!zlimits.empty()) {  // to create the axis limit statements
            std::vector<std::string> limitList = {"zmin = ", "zmax = "};

            for (size_t i = 0; i < zlimits.size(); ++i) {
                // set the axis limits as much as provided
                outputFile  << limitList[i] << zlimits[i] << ", ";
            } 
            outputFile << "\n";
        }

        // provide view profile only when view is given in a vector of two numbers
        if (view.size() == 2) {  
            outputFile << "view= {" << view[0] << "}{" << view[1] << "},\n";
        }
        outputFile << "legend style={at={(1.2,1), anchor=north west}},\n"
                   << "grid = major, \n"
                //    << "cycle list/Set1, \n"
                   << "] \n";        
    }
    
    // Consruct a \addplot command
    std::string addplot = "\\addplot3[";                        // open \addplot3[...]
    if (!plotStyle.empty()) { addplot += plotStyle + ", "; }    // specify the plot style
    if (plotStyle == "surf") { addplot += "shader=faceted interp, "; } // surface plot style option

    addplot += "] table [x index = " + std::to_string(dataLoc[0])
                + ", y index = " + std::to_string(dataLoc[1])
                + ", z index = " + std::to_string(dataLoc[2])
                + ", col sep = comma] {" + dataFile + "};";

    outputFile << addplot << "\n"   // \addplot
               << endAxis << "\n"   // \end{axis}
               << endTikz << "\n"   // \end{tikzpicture}
               << endDoc;           // \end{document}
    outputFile.close();

    std::string cmd = "pdflatex -interaction=nonstopmode \"" + dir + "\" > pdflatex.log 2>&1";
    
    int result = system(cmd.c_str());

    if (result == 0)
        std::cout << "Compilation successful. Check " << filename << ".pdf\n";
    else
        std::cout << "Compilation failed.\n";
    
    Clean_up_aux(filename);    
}

void Clean_up_aux(const std::string& filename)
{   // Clean up auxiliary files (keep .tex and .pdf)
    std::vector<std::string> auxFiles = {
        // filename + ".tex",       // activate this to delete .tex file 
        filename + ".aux",
        filename + ".log",
        filename + ".out",
        filename + ".toc"
    };

    for (const auto& f : auxFiles) {
        std::remove(f.c_str());  // C standard library function
    }       
}

#endif