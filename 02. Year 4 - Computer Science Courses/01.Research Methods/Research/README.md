# EngageMoodle

**A learning-analytics and feedback-tracking add-on for Moodle: design and evaluation at an Ethiopian university**

> Working title of the research paper: *Improving Forum Responsiveness and Student Engagement in Moodle through a Learning-Analytics Dashboard: Design and Evaluation at an Ethiopian University*

Course project for **Research Methods in Computer Science (RMCS)**, Debre Tabor University, Group 8. Instructor: Sisay Yemata.

**Project status:** research phase (Weeks 1–9 documented). The software is **not built yet**; design starts in Week 10.

---

## 1. Overview

Teachers who use Moodle often cannot see quickly which students are disengaged or which forum questions are still unanswered. Students in earlier studies named delayed teacher replies, information noise, and use of the platform only as a content repository as weaknesses (Cacheiro-Gonzalez et al., 2019). Early reports from Moroccan universities also mention high dropout, with about 10% of learners finishing a course (Ouadoud et al., 2021).

EngageMoodle is planned as a small, teacher-facing Moodle add-on that:

- reads interaction data that Moodle already records,
- measures how long teachers take to reply to student forum posts,
- shows teachers which students are inactive and which posts are unanswered.

The project is a **research-oriented software project**: we build a small tool and evaluate it with real users, so the result is both a working artefact and new knowledge.

## 2. Research gap

The three core papers describe platform features (Liu et al., 2020; Ouadoud et al., 2021) or students' perceptions (Cacheiro-Gonzalez et al., 2019). Among the sources we reviewed, none:

1. combines perception data with objective platform-usage data,
2. builds and tests a lightweight tool for slow feedback and weak forum interaction,
3. does this in an Ethiopian university setting.

This statement is limited to the sources reviewed; we do not claim that no other study exists.

## 3. Objectives and research questions

**General objective:** design, implement, and evaluate a learning-analytics and feedback-tracking add-on for Moodle that helps teachers improve forum responsiveness and student engagement.

**Specific objectives**

1. Measure how students perceive the usability and educational value of Moodle.
2. Describe how students use Moodle (visits, time on course, forum participation).
3. Measure teacher response time in course forums.
4. Design and implement a dashboard and response-time tracker for teachers.
5. Evaluate the effect of the tool on forum responsiveness and engagement.

**Research questions**

| ID | Question |
|---|---|
| RQ1 | How do students perceive the usability and educational value of Moodle at our university? |
| RQ2 | How do students use Moodle in terms of visits, time on course, and forum participation? |
| RQ3 | How long do teachers take to reply to student forum posts, and how does this relate to perceived feedback quality? |
| RQ4 | Does the dashboard reduce unanswered posts and improve engagement? |

## 4. Planned solution

| Component | What it does |
|---|---|
| Perception and usability survey | Questionnaire adapted from Cacheiro-Gonzalez et al. (2019), plus the System Usability Scale (Bangor et al., 2008) |
| Moodle log collector | Extracts visits, time on course, and forum events from the Moodle standard log store |
| Forum response-time tracker | Time from a student post to the first instructor reply; flags unanswered posts |
| Teacher engagement dashboard | Inactive students, participation trends, unanswered posts |
| SCORM/IMS packaging *(optional)* | Reusable course content packages |

**Design principle:** teacher-facing and lightweight. It uses data Moodle already records and asks nothing extra from students except a short survey, because earlier Ethiopian studies report limited devices and slow internet (Dejene & Tilahun, 2024).

## 5. Methodology (summary)

- **Design:** mixed methods (Creswell & Creswell, 2018) with a design-science element (Hevner et al., 2004).
- **Sample:** one or two Computer Science courses that use Moodle forums, their students, and their instructors (to be confirmed with the department).
- **Phases:** (1) baseline data, (2) development, (3) intervention with the dashboard, (4) evaluation.
- **Instruments:** student questionnaire, SUS, Moodle logs, response-time tracker, short instructor interview.
- **Analysis:** descriptive statistics, Cronbach's alpha, Spearman correlation, Wilcoxon signed-rank / Mann–Whitney U tests, and content analysis of open answers.
- **Ethics and privacy:** written permission, informed consent, pseudonymised data, data minimisation, no use of the dashboard for grading.

## 6. Technology stack (planned)

| Purpose | Choice |
|---|---|
| Platform | Moodle (version to be confirmed with the university ICT office) |
| Server | Linux, Apache, PHP, MySQL/MariaDB or PostgreSQL |
| Add-on | PHP Moodle plugin; HTML, CSS, JavaScript for the dashboard |
| Data analysis | Python, Jupyter Notebook (pandas, SciPy, matplotlib) |
| Diagrams | draw.io |
| Version control | Git |

A separate Moodle **test site** (laptop or virtual machine) is used for development. The university's production site is not modified without permission.

## 7. Repository structure (planned)

```
EngageMoodle/
├── README.md
├── docs/            # project report (Weeks 1–9), diagrams, survey instruments
├── plugin/          # Moodle add-on source code (Week 10 onward)
├── analysis/        # Jupyter notebooks and scripts for data analysis
└── data/            # pseudonymised sample data only (never raw personal data)
```

> No installation or usage instructions are given yet because the software has not been developed. They will be added after the implementation weeks.

## 8. Progress

| Week | Deliverable | Status |
|---|---|---|
| 1 | Definitions, titles, selected papers | Done |
| 2 | Core ideas of the three papers | Done |
| 3 | Methodology comparison | Done |
| 4 | Research gap | Done |
| 5 | Proposed solution | Done |
| 6 | Introduction | Done (draft) |
| 7 | Literature review | Done |
| 8 | Methodology | Done |
| 9 | Design tools | Done |
| 10–14 | Design, evaluation plan, results, discussion, final paper | Planned |

## 9. Team

**Group 8**, Debre Tabor University

| Name | ID |
|---|---|
| Eyob Tsegaw | 6556 |
| *(add members)* | *(add IDs)* |

## 10. References

- Abich, Y., & Eriku, G. A. (2023). *Challenges and opportunities for the adoption of e-learning at University of Gondar: A qualitative study* (Working Paper Series 1.0). Mastercard Foundation e-Learning Initiative. https://doi.org/10.14507/MCF-eLi.I6
- Bangor, A., Kortum, P. T., & Miller, J. T. (2008). An empirical evaluation of the System Usability Scale. *International Journal of Human–Computer Interaction, 24*(6), 574–594. https://doi.org/10.1080/10447310802205776
- Cacheiro-Gonzalez, M. L., Medina-Rivilla, A., Dominguez-Garrido, M. C., & Medina-Dominguez, M. (2019). The learning platform in distance higher education: Student's perceptions. *Turkish Online Journal of Distance Education, 20*(1), 71–95. https://doi.org/10.17718/tojde.522387
- Creswell, J. W., & Creswell, J. D. (2018). *Research design: Qualitative, quantitative, and mixed methods approaches* (5th ed.). SAGE Publications.
- Dejene, W., & Tilahun, D. (2024). How ready are our students for e-learning? Evidence from Ethiopia. *Discover Education, 3*, Article 283. https://doi.org/10.1007/s44217-024-00359-5
- Gorsky, P., & Blau, I. (2009). Online teaching effectiveness: A tale of two instructors. *The International Review of Research in Open and Distributed Learning, 10*(3). https://doi.org/10.19173/irrodl.v10i3.712
- Hevner, A. R., March, S. T., Park, J., & Ram, S. (2004). Design science in information systems research. *MIS Quarterly, 28*(1), 75–105. https://doi.org/10.2307/25148625
- Liu, Z.-Y., Lomovtseva, N., & Korobeynikova, E. (2020). Online learning platforms: Reconstructing modern higher education. *International Journal of Emerging Technologies in Learning (iJET), 15*(13), 4–21. https://doi.org/10.3991/ijet.v15i13.14645
- Martin, F., Wang, C., & Sadaf, A. (2018). Student perception of helpfulness of facilitation strategies that enhance instructor presence, connectedness, engagement and learning in online courses. *The Internet and Higher Education, 37*, 52–65. https://doi.org/10.1016/j.iheduc.2018.01.003
- Moodle. (n.d.). *Installing Moodle*. MoodleDocs. https://docs.moodle.org/503/en/Installing_Moodle
- Moodle. (n.d.). *Logging*. MoodleDocs. https://docs.moodle.org/en/Logging
- Ouadoud, M., Rida, N., & Chafiq, T. (2021). Overview of e-learning platforms for teaching and learning. *International Journal of Recent Contributions from Engineering, Science & IT (iJES), 9*(1), 50–70. https://doi.org/10.3991/ijes.v9i1.21111
- Schwendimann, B. A., Rodriguez-Triana, M. J., Vozniuk, A., Prieto, L. P., Boroujeni, M. S., Holzer, A., Gillet, D., & Dillenbourg, P. (2017). Perceiving learning at a glance: A systematic literature review of learning dashboard research. *IEEE Transactions on Learning Technologies, 10*(1), 30–41. https://doi.org/10.1109/TLT.2016.2599522
- Verbert, K., Govaerts, S., Duval, E., Santos, J. L., Van Assche, F., Parra, G., & Klerkx, J. (2014). Learning dashboards: An overview and future research opportunities. *Personal and Ubiquitous Computing, 18*(6), 1499–1514. https://doi.org/10.1007/s00779-013-0751-2

## 11. License

*To be decided by the group (for example MIT or GPL-3.0, since Moodle plugins are normally released under GPL).*