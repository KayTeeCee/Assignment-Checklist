Info:
Saved data for courses, categories, and assignments is stored here.
We use this file to load from at the start of the program, and save any changes made during the program at the end when exiting.

Format:
{
    “Courses”:[
    	“<Course Name>”:{
    		“Grade”:<Current grade>,
    		“Categories”:[
    			“<Category Name>”:{
    				“Category Value” : <% value out of total grade>,
    				“Assignments”:[
    					“<Assignment 1 Name>”:{
    						“Point Value”: <Points>,
    							“Due Date” : “<Due Date>”,
    				    }
        				“<Assignment 2 Name>” : {
        					“Point Value”: <Points>,
        					“Due Date” : “<Due Date>”,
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
 
Example:
{
    “Courses”:[
    	“Data Structures and Algorithms”:{
    		“Grade”:0.92,
    		“Categories”:[
    			“Homework Exercises”:{
    				“Category Value”:0.25,
    				“Assignments”:[
    					“Homework Exercise 1”:{
    						“Point Value”:100,
    						“Due Date”:9,20,2026,
    				    }
        				“<Homework Exercise 2>”:{
        					“Point Value”:100,
        					“Due Date”:10,4,2026,
        				}
    				]
    			}
                “LeetCode Programming”:{
    				“Category Value”:0.20,
    				“Assignments”:[
    					“LeetCode Activity 1”:{
    						“Point Value”:10,
    						“Due Date”:9,6,2026,
    				    }
        				“<LeetCode Activity 2>”:{
        					“Point Value”:10,
        					“Due Date”:9,20,2026,
        				}
    				]
    			}
                “Midterm Exam”:{
    				“Category Value”:0.15,
    				“Assignments”:[
    					“Study for Midterm Exam”:{
    						“Point Value”:80,
    						“Due Date”:10,27,2026,
    				    }
    				]
    			}
                “Group Project”:{
    				“Category Value”:0.20,
    				“Assignments”:[
    					“Project Specs”:{
    						“Point Value”:0,
    						“Due Date”:10,25,2026,
    				    }
                        “Progress Update Presentation”:{
    						“Point Value”:0,
    						“Due Date”:11,23,2026,
    				    }
                        “Project Submission”:{
    						“Point Value”:65,
    						“Due Date”:11,29,2026,
    				    }
                        “Final Presentation”:{
    						“Point Value”:0,
    						“Due Date”:12,30,2026,
    				    }
    				]
    			}
                “Final Exam”:{
    				“Category Value”:0.20,
    				“Assignments”:[
    					“Study for Final Exam”:{
    						“Point Value”:107,
    						“Due Date”:12,9,2026,
    				    }
    				]
    			}
    		]
    	}
    ]
}
