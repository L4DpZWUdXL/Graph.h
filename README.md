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
                fig2.plot3("Bspline_basis_2D_p_2_q_1.csv",{0,1,6}, 
                           "Basis Function", "", "surf", true);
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

    Author: M.Kim
    Date:   Oct-2-2025
    -------------------------------------------------------------
*/
