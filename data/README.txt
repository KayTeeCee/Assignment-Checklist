Info:
Saved data for courses, categories, and assignments is stored here.
We use this file to load from at the start of the program, and save any changes made during the program at the end when exiting.

Format:
{
    “Courses”:[
    	“<Course Name>”:{
    		“Grade”:<Current grade>,
            "Letter Ranges":<letterRange[4]>,
    		“Categories”:[
    			“<Category Name>”:{
    				“Category Value” : <% value out of total grade>,
    				“Assignments”:[
    					“<Assignment 1 Name>”:{
    						“Point Value”: <Points>,
    						“Due Date” : “<dueDate[3]>”
                            "Is Complete?":<isComplete>"
    				    }
        				“<Assignment 2 Name>” : {
        					“Point Value”: <Points>,
        					“Due Date” : “<dueDate[3]>”
                            "Is Complete?":<isComplete>"
        				}
                        ...Next Assignments...
    				]
    			}
                ...Next Categories...
    		]
    	}
        ...Next Courses...
    ]
}
 
Example (for a single course):
{
    “Courses”:[
    	“Data Structures and Algorithms”:{
    		“Grade”:0.92,
            "Letter Ranges":90.0,80.0,70.0,60.0,
    		“Categories”:[
    			“Homework Exercises”:{
    				“Category Value”:0.25,
    				“Assignments”:[
    					“Homework Exercise 1”:{
    						“Point Value”:100,
    						“Due Date”:2026,20,9,
                            "Is Complete?":false
    				    }
        				“<Homework Exercise 2>”:{
        					“Point Value”:100,
        					“Due Date”:2026,4,10,
                            "Is Complete?":false
        				}
    				]
    			}
                “LeetCode Programming”:{
    				“Category Value”:0.20,
    				“Assignments”:[
    					“LeetCode Activity 1”:{
    						“Point Value”:10,
    						“Due Date”:2026,6,9,
                            "Is Complete?":false
    				    }
        				“<LeetCode Activity 2>”:{
        					“Point Value”:10,
        					“Due Date”:2026,20,9,
                            "Is Complete?":false
        				}
    				]
    			}
                “Midterm Exam”:{
    				“Category Value”:0.15,
    				“Assignments”:[
    					“Study for Midterm Exam”:{
    						“Point Value”:80,
    						“Due Date”:2026,27,10,
                            "Is Complete?":false
    				    }
    				]
    			}
                “Group Project”:{
    				“Category Value”:0.20,
    				“Assignments”:[
    					“Project Specs”:{
    						“Point Value”:0,
    						“Due Date”:2026,25,10,
                            "Is Complete?":false
    				    }
                        “Progress Update Presentation”:{
    						“Point Value”:0,
    						“Due Date”:2026,23,11,
                            "Is Complete?":false
    				    }
                        “Project Submission”:{
    						“Point Value”:65,
    						“Due Date”:2026,29,11,
                            "Is Complete?":false
    				    }
                        “Final Presentation”:{
    						“Point Value”:0,
    						“Due Date”:2026,30,12,
                            "Is Complete?":false
    				    }
    				]
    			}
                “Final Exam”:{
    				“Category Value”:0.20,
    				“Assignments”:[
    					“Study for Final Exam”:{
    						“Point Value”:107,
    						“Due Date”:2026,9,12,
                            "Is Complete?":false
    				    }
    				]
    			}
    		]
    	}
    ]
}
